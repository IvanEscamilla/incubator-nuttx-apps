/****************************************************************************
 * apps/wireless/bluetooth/nimble/include/config/config.h
 ****************************************************************************/

#ifndef __APPS_WIRELESS_BLUETOOTH_NIMBLE_INCLUDE_CONFIG_CONFIG_H
#define __APPS_WIRELESS_BLUETOOTH_NIMBLE_INCLUDE_CONFIG_CONFIG_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <assert.h>
#include <stddef.h>

/****************************************************************************
 * Public Types
 ****************************************************************************/

/* Minimal Mynewt config API required by NimBLE Mesh settings.
 */

typedef int conf_handler_set_t(int argc, char *argv[], char *val);
typedef int conf_handler_commit_t(void);

struct conf_handler
{
  const char *ch_name;
  void *ch_get;
  conf_handler_set_t *ch_set;
  conf_handler_commit_t *ch_commit;
  void *ch_export;
};

int conf_register(struct conf_handler *handler);
int conf_load(void);
int conf_save_one(const char *name, const char *value);

/* Public Function Prototypes ***********************************************/

/* Intended for host tests.  Production uses
 * CONFIG_NIMBLE_MESH_SETTINGS_PATH.
 */

int nuttx_conf_set_path(const char *path);

#endif
