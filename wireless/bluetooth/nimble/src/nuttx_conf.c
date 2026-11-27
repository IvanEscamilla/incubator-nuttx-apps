/****************************************************************************
 * apps/wireless/bluetooth/nimble/src/nuttx_conf.c
 ****************************************************************************/

#include <config/config.h>

#include <errno.h>
#include <stdbool.h>
#include <pthread.h>
#include <stdlib.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <syslog.h>
#include <unistd.h>

#ifndef CONFIG_NIMBLE_MESH_SETTINGS_PATH
#  define CONFIG_NIMBLE_MESH_SETTINGS_PATH "/data/nimble_mesh.conf"
#endif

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

static pthread_mutex_t g_save_lock = PTHREAD_MUTEX_INITIALIZER;
static bool g_frozen;

/* After nuttx_conf_freeze() saves are dropped until the next boot (used by
 * `hmp mesh wipe` so pending Mesh stores cannot recreate the file). */

void nuttx_conf_freeze(void)
{
  pthread_mutex_lock(&g_save_lock);
  g_frozen = true;
  pthread_mutex_unlock(&g_save_lock);
}

/* A handler is selected by prefix: ch_name "bt_mesh/Net" matches the record
 * "bt_mesh/Net" and ch_name "bt_mesh" matches every "bt_mesh/..." record.
 * argv holds the path components after the handler name (Mynewt
 * conf_parse_and_lookup semantics). */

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

      if (g_handlers[i]->ch_set == NULL || strncmp(name, g_handlers[i]->ch_name, n) != 0 ||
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
           * prevent later Mesh/CDB records from restoring. */
          while ((ch = fgetc(file)) != '\n' && ch != EOF) { }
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
          /* Never log the value: Mesh settings values can contain keys. */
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

static char *g_save_buf;

static int conf_save_locked(const char *name, const char *value,
                            char *tmp, char *line);

int conf_save_one(const char *name, const char *value)
{
  /* Saves normally run on the NimBLE host task (6 KiB stack), so the two
   * 768-byte work buffers live in one block allocated once from the user
   * heap (PSRAM on the Hub Mini Plus; internal RAM is nearly full) and
   * guarded by a mutex in case another task ever saves. */
  char *tmp;
  char *line;
  int rc;

  pthread_mutex_lock(&g_save_lock);
  if (g_frozen)
    {
      pthread_mutex_unlock(&g_save_lock);
      return 0;
    }

  if (g_save_buf == NULL)
    {
      g_save_buf = malloc(2 * NUTTX_CONF_LINE_MAX);
    }

  if (g_save_buf == NULL)
    {
      pthread_mutex_unlock(&g_save_lock);
      return -ENOMEM;
    }

  tmp = g_save_buf;
  line = g_save_buf + NUTTX_CONF_LINE_MAX;
  rc = conf_save_locked(name, value, tmp, line);
  pthread_mutex_unlock(&g_save_lock);
  return rc;
}

static int conf_save_locked(const char *name, const char *value,
                            char *tmp, char *line)
{
  FILE *old;
  FILE *out;
  int fd;
  int rc = 0;

  if (name == NULL || name[0] == '\0' || strchr(name, '=') != NULL ||
      strchr(name, '\n') != NULL || (value != NULL &&
      (strchr(value, '\n') != NULL || strchr(value, '\r') != NULL)) ||
      strlen(name) + (value == NULL ? 0 : strlen(value)) + 2 >
      NUTTX_CONF_LINE_MAX ||
      snprintf(tmp, NUTTX_CONF_LINE_MAX, "%s.tmp", g_path) >= (int)NUTTX_CONF_LINE_MAX)
    {
      return -EINVAL;
    }

  old = fopen(g_path, "r");
  out = fopen(tmp, "w");
  if (out == NULL)
    {
      if (old != NULL) fclose(old);
      return -errno;
    }

  while (old != NULL && fgets(line, NUTTX_CONF_LINE_MAX, old) != NULL)
    {
      char *equals;
      size_t len = strlen(line);
      if (len == NUTTX_CONF_LINE_MAX - 1 && line[len - 1] != '\n')
        {
          rc = -ENAMETOOLONG;
          break;
        }
      equals = strchr(line, '=');
      if (equals == NULL || (size_t)(equals - line) != strlen(name) ||
          strncmp(line, name, strlen(name)) != 0)
        {
          if (fputs(line, out) == EOF) { rc = -EIO; break; }
        }
    }

  if (old != NULL) fclose(old);
  if (rc == 0 && value != NULL && value[0] != '\0' &&
      fprintf(out, "%s=%s\n", name, value) < 0)
    {
      rc = -EIO;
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
