/****************************************************************************
 * apps/wireless/bluetooth/nimble/include/base64/base64.h
 *
 * Mynewt base64 API used by the NimBLE Mesh settings glue.
 ****************************************************************************/

#ifndef __APPS_WIRELESS_BLUETOOTH_NIMBLE_INCLUDE_BASE64_BASE64_H
#define __APPS_WIRELESS_BLUETOOTH_NIMBLE_INCLUDE_BASE64_BASE64_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <stdint.h>

/****************************************************************************
 * Public Pre-processor Definitions
 ****************************************************************************/

/* Encoded size without the terminating NUL.
 */

#define BASE64_ENCODE_SIZE(__size) ((((__size) + 2) / 3) * 4)

/* Encode len bytes into dst; a NUL is appended when null_terminate is
 * non-zero.  Returns the encoded length (without the NUL).
 */

int base64_encode(const void *src, int len, char *dst,
                  uint8_t null_terminate);

/* Decode a NUL-terminated string into dst (which must hold at least 3/4 of
 * the string length).  Returns the decoded length or -1.
 */

int base64_decode(const char *str, char *dst);

#endif
