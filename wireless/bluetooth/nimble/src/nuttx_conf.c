/****************************************************************************
 * apps/wireless/bluetooth/nimble/src/nuttx_conf.c
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <config/config.h>

#include <errno.h>
#include <stdbool.h>
#include <pthread.h>
#include <sched.h>
#include <stdlib.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <syslog.h>
#include <unistd.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#ifndef CONFIG_NIMBLE_MESH_SETTINGS_PATH
#  define CONFIG_NIMBLE_MESH_SETTINGS_PATH "/data/nimble_mesh.conf"
#endif

/****************************************************************************
 * Private Data
 ****************************************************************************/

#define NUTTX_CONF_HANDLERS 16
#define NUTTX_CONF_LINE_MAX 768
#define NUTTX_CONF_ARGS_MAX 8
#define NUTTX_CONF_NAME_MAX 128

static struct conf_handler *g_handlers[NUTTX_CONF_HANDLERS];
static size_t g_handler_count;
static const char *g_path = CONFIG_NIMBLE_MESH_SETTINGS_PATH;

int nuttx_conf_set_path(const char *path)
{
  if (path == NULL || path[0] == '\0')
    {
      return -EINVAL;
    }

  g_path = path;
  return 0;
}

int conf_register(struct conf_handler *handler)
{
  if (handler == NULL || handler->ch_name == NULL || g_handler_count ==
      NUTTX_CONF_HANDLERS)
    {
      return -EINVAL;
    }

  g_handlers[g_handler_count++] = handler;
  return 0;
}

/* Saves are queued and written by a low priority writer thread, so the
 * NimBLE host task never waits for the file system (a LittleFS rewrite takes
 * long enough to stall the host and time out segmented Mesh messages).  The
 * queue holds the last value per record name; the writer applies everything
 * pending in one atomic rewrite (temp file, fsync, rename).  g_save_lock
 * guards the queue, g_file_lock serializes the file writes.
 */

#define NUTTX_CONF_QUEUE_MAX    24
#define NUTTX_CONF_WRITER_STACK 6144
#define NUTTX_CONF_WRITER_PRIO  50

struct conf_pending
{
  char *name;
  char *value;            /* NULL or empty: delete the record */
};

static pthread_mutex_t g_save_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t g_save_cond = PTHREAD_COND_INITIALIZER;  /* work */
static pthread_cond_t g_space_cond = PTHREAD_COND_INITIALIZER; /* room */
static pthread_mutex_t g_file_lock = PTHREAD_MUTEX_INITIALIZER;
static struct conf_pending g_queue[NUTTX_CONF_QUEUE_MAX];
static size_t g_queue_count;
static bool g_frozen;
static bool g_writer_started;
static bool g_writing;
static unsigned int g_writes;
static int g_write_error;

/* Public counters only: never expose names or stored values. */

void nuttx_conf_diagnostics(unsigned int *queued, bool *active,
                            unsigned int *completed, int *error)
{
  pthread_mutex_lock(&g_save_lock);
  *queued = g_queue_count;
  *active = g_writing;
  *completed = g_writes;
  *error = g_write_error;
  pthread_mutex_unlock(&g_save_lock);
}

/****************************************************************************
 * Private Functions
 ****************************************************************************/

/****************************************************************************
 * Name: conf_pending_free
 ****************************************************************************/

static void conf_pending_free(struct conf_pending *p)
{
  free(p->name);
  free(p->value);
  p->name = NULL;
  p->value = NULL;
}

/* After nuttx_conf_freeze() saves are dropped until the next boot (used by
 * `hmp mesh wipe` so pending Mesh stores cannot recreate the file).  Waits
 * for a write in progress and discards what is still queued.
 */

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: nuttx_conf_freeze
 ****************************************************************************/

void nuttx_conf_freeze(void)
{
  size_t i;

  pthread_mutex_lock(&g_file_lock);
  pthread_mutex_lock(&g_save_lock);
  g_frozen = true;
  for (i = 0; i < g_queue_count; i++)
    {
      conf_pending_free(&g_queue[i]);
    }

  g_queue_count = 0;
  pthread_cond_broadcast(&g_space_cond);
  pthread_mutex_unlock(&g_save_lock);
  pthread_mutex_unlock(&g_file_lock);
}

/* Wait until every queued save is in the file (read-your-writes before a
 * load).  A freeze discards the queue, so it also ends the wait.
 */

static void conf_flush(void)
{
  pthread_mutex_lock(&g_save_lock);
  while (g_queue_count > 0 && !g_frozen)
    {
      pthread_cond_wait(&g_space_cond, &g_save_lock);
    }

  pthread_mutex_unlock(&g_save_lock);
  pthread_mutex_lock(&g_file_lock);
  pthread_mutex_unlock(&g_file_lock);
}

/* A handler is selected by prefix: ch_name "bt_mesh/Net" matches the record
 * "bt_mesh/Net" and ch_name "bt_mesh" matches every "bt_mesh/..." record.
 * argv holds the path components after the handler name (Mynewt
 * conf_parse_and_lookup semantics).
 */

static int conf_dispatch(char *name, char *value)
{
  char copy[NUTTX_CONF_NAME_MAX];
  char *argv[NUTTX_CONF_ARGS_MAX];
  size_t namelen = strlen(name);
  size_t i;
  int rc = 0;

  if (namelen == 0)
    {
      return -EINVAL;
    }

  if (namelen >= sizeof(copy))
    {
      return -ENAMETOOLONG;
    }

  for (i = 0; i < g_handler_count; i++)
    {
      size_t n = strlen(g_handlers[i]->ch_name);
      char *p;
      int argc = 0;
      int one;

      if (g_handlers[i]->ch_set == NULL ||
          strncmp(name, g_handlers[i]->ch_name, n) != 0 ||
          (name[n] != '/' && name[n] != '\0'))
        {
          continue;
        }

      memcpy(copy, name, namelen + 1);
      p = copy + n;
      while (*p == '/')
        {
          *p++ = '\0';
          if (argc == NUTTX_CONF_ARGS_MAX)
            {
              return -ENAMETOOLONG;
            }

          argv[argc++] = p;
          p = strchr(p, '/');
          if (p == NULL)
            {
              break;
            }
        }

      one = g_handlers[i]->ch_set(argc, argv, value);
      if (one != 0 && rc == 0)
        {
          rc = one;
        }
    }

  return rc;
}

int conf_load(void)
{
  FILE *file;
  char line[NUTTX_CONF_LINE_MAX];
  int rc = 0;
  size_t i;

  conf_flush();

  file = fopen(g_path, "r");
  if (file == NULL)
    {
      return errno == ENOENT ? 0 : -errno;
    }

  while (fgets(line, sizeof(line), file) != NULL)
    {
      char *equals;
      size_t len = strlen(line);

      if (len == sizeof(line) - 1 && line[len - 1] != '\n')
        {
          int ch;

          /* Mynewt replays independent entries: one bad record must not
           * prevent later Mesh/CDB records from restoring.
           */

          while ((ch = fgetc(file)) != '\n' && ch != EOF)
            {
            }

          syslog(LOG_WARNING, "nimble conf: skipped oversized entry\n");
          continue;
        }

      line[strcspn(line, "\r\n")] = '\0';
      equals = strchr(line, '=');
      if (equals == NULL || equals == line)
        {
          syslog(LOG_WARNING, "nimble conf: skipped malformed entry\n");
          continue;
        }

      *equals++ = '\0';
      rc = conf_dispatch(line, equals);
      if (rc != 0)
        {
          /* Never log the value: Mesh settings values can contain keys.
           */

          syslog(LOG_WARNING, "nimble conf: skipped key %s (%d)\n", line,
                 rc);
          rc = 0;
          continue;
        }
    }

  fclose(file);
  if (rc != 0)
    {
      return rc;
    }

  for (i = 0; i < g_handler_count; i++)
    {
      if (g_handlers[i]->ch_commit != NULL)
        {
          rc = g_handlers[i]->ch_commit();
          if (rc != 0)
            {
              return rc;
            }
        }
    }

  return 0;
}

static int conf_write_batch(struct conf_pending *batch, size_t count,
                            char *tmp, char *line)
{
  FILE *old;
  FILE *out;
  size_t i;
  int fd;
  int rc = 0;

  if (snprintf(tmp, NUTTX_CONF_LINE_MAX, "%s.tmp", g_path) >=
      (int)NUTTX_CONF_LINE_MAX)
    {
      return -EINVAL;
    }

  old = fopen(g_path, "r");
  out = fopen(tmp, "w");
  if (out == NULL)
    {
      if (old != NULL)
        {
          fclose(old);
        }

      return -errno;
    }

  while (old != NULL && fgets(line, NUTTX_CONF_LINE_MAX, old) != NULL)
    {
      char *equals;
      bool replaced = false;
      size_t len = strlen(line);
      if (len == NUTTX_CONF_LINE_MAX - 1 && line[len - 1] != '\n')
        {
          rc = -ENAMETOOLONG;
          break;
        }

      equals = strchr(line, '=');
      for (i = 0; equals != NULL && i < count; i++)
        {
          if ((size_t)(equals - line) == strlen(batch[i].name) &&
              strncmp(line, batch[i].name, strlen(batch[i].name)) == 0)
            {
              replaced = true;
              break;
            }
        }

      if (!replaced && fputs(line, out) == EOF)
        {
          rc = -EIO;
          break;
        }
    }

  if (old != NULL)
    {
      fclose(old);
    }

  for (i = 0; rc == 0 && i < count; i++)
    {
      if (batch[i].value != NULL && batch[i].value[0] != '\0' &&
          fprintf(out, "%s=%s\n", batch[i].name, batch[i].value) < 0)
        {
          rc = -EIO;
        }
    }

  if (fflush(out) != 0 || (fd = fileno(out)) < 0 || fsync(fd) != 0)
    {
      rc = -errno;
    }

  fclose(out);
  if (rc == 0 && rename(tmp, g_path) != 0)
    {
      rc = -errno;
    }

  return rc;
}

static void *conf_writer(void *arg)
{
  /* Work buffers and the batch live in the user heap (PSRAM on the Hub Mini
   * Plus; internal RAM is nearly full), not on this thread's stack.
   */

  struct conf_pending *batch;
  char *buf;
  size_t count;
  int rc;

  (void)arg;
  batch = malloc(sizeof(*batch) * NUTTX_CONF_QUEUE_MAX);
  buf = malloc(2 * NUTTX_CONF_LINE_MAX);
  if (batch == NULL || buf == NULL)
    {
      syslog(LOG_ERR, "conf: writer out of memory\n");
      free(batch);
      free(buf);
      return NULL;
    }

  for (; ; )
    {
      pthread_mutex_lock(&g_save_lock);
      while (g_queue_count == 0)
        {
          pthread_cond_wait(&g_save_cond, &g_save_lock);
        }

      /* Take the file lock before releasing the queue so a freeze cannot
       * slip in between and see the batch as neither queued nor written.
       */

      pthread_mutex_unlock(&g_save_lock);
      pthread_mutex_lock(&g_file_lock);
      pthread_mutex_lock(&g_save_lock);
      count = g_queue_count;
      memcpy(batch, g_queue, sizeof(*batch) * count);
      memset(g_queue, 0, sizeof(g_queue));
      g_queue_count = 0;
      g_writing = count > 0;
      pthread_cond_broadcast(&g_space_cond);
      pthread_mutex_unlock(&g_save_lock);

      if (count > 0)
        {
          rc = conf_write_batch(batch, count, buf,
                                buf + NUTTX_CONF_LINE_MAX);
          if (rc != 0)
            {
              syslog(LOG_ERR, "conf: save of %zu records failed %d\n",
                     count, rc);
            }

          while (count > 0)
            {
              conf_pending_free(&batch[--count]);
            }

          pthread_mutex_lock(&g_save_lock);
          g_writing = false;
          g_writes++;
          g_write_error = rc;
          pthread_mutex_unlock(&g_save_lock);
        }

      pthread_mutex_unlock(&g_file_lock);
    }

  return NULL;
}

static int conf_start_writer(void)
{
  pthread_attr_t attr;
  struct sched_param sp;
  pthread_t tid;
  int rc;

  pthread_attr_init(&attr);
  pthread_attr_setstacksize(&attr, NUTTX_CONF_WRITER_STACK);
  sp.sched_priority = NUTTX_CONF_WRITER_PRIO;
  pthread_attr_setschedparam(&attr, &sp);
  rc = pthread_create(&tid, &attr, conf_writer, NULL);
  pthread_attr_destroy(&attr);
  if (rc == 0)
    {
      pthread_setname_np(tid, "conf_writer");
      pthread_detach(tid);
    }

  return -rc;
}

int conf_save_one(const char *name, const char *value)
{
  struct conf_pending *p = NULL;
  size_t i;
  char *vcopy = NULL;
  char *ncopy = NULL;
  int rc = 0;

  if (name == NULL || name[0] == '\0' || strchr(name, '=') != NULL ||
      strchr(name, '\n') != NULL || (value != NULL &&
      (strchr(value, '\n') != NULL || strchr(value, '\r') != NULL)) ||
      strlen(name) + (value == NULL ? 0 : strlen(value)) + 2 >
      NUTTX_CONF_LINE_MAX)
    {
      return -EINVAL;
    }

  if (value != NULL && value[0] != '\0')
    {
      vcopy = strdup(value);
      if (vcopy == NULL)
        {
          return -ENOMEM;
        }
    }

  pthread_mutex_lock(&g_save_lock);
  if (g_frozen)
    {
      pthread_mutex_unlock(&g_save_lock);
      free(vcopy);
      return 0;
    }

  if (!g_writer_started)
    {
      rc = conf_start_writer();
      if (rc != 0)
        {
          pthread_mutex_unlock(&g_save_lock);
          free(vcopy);
          return rc;
        }

      g_writer_started = true;
    }

  for (i = 0; i < g_queue_count; i++)
    {
      if (strcmp(g_queue[i].name, name) == 0)
        {
          p = &g_queue[i];
          break;
        }
    }

  if (p == NULL)
    {
      /* Bounded queue: wait for the writer only when it is full. */

      while (g_queue_count == NUTTX_CONF_QUEUE_MAX && !g_frozen)
        {
          pthread_cond_wait(&g_space_cond, &g_save_lock);
        }

      ncopy = g_frozen ? NULL : strdup(name);
      if (ncopy == NULL)
        {
          pthread_mutex_unlock(&g_save_lock);
          free(vcopy);
          return g_frozen ? 0 : -ENOMEM;
        }

      p = &g_queue[g_queue_count++];
      p->name = ncopy;
      p->value = NULL;
    }

  free(p->value);
  p->value = vcopy;
  pthread_cond_signal(&g_save_cond);
  pthread_mutex_unlock(&g_save_lock);
  return 0;
}
