/****************************************************************************
 * apps/wireless/bluetooth/nimble/src/nuttx_base64.c
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <base64/base64.h>

/****************************************************************************
 * Private Data
 ****************************************************************************/

static const char g_alphabet[] =
  "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

/****************************************************************************
 * Private Functions
 ****************************************************************************/

int base64_encode(const void *src, int len, char *dst,
                  uint8_t null_terminate)
{
  const uint8_t *in = src;
  int out = 0;
  int i;

  for (i = 0; i < len; i += 3)
    {
      uint32_t v = (uint32_t)in[i] << 16;
      int n = len - i;

      if (n > 1)
        {
          v |= (uint32_t)in[i + 1] << 8;
        }

      if (n > 2)
        {
          v |= in[i + 2];
        }

      dst[out++] = g_alphabet[(v >> 18) & 63];
      dst[out++] = g_alphabet[(v >> 12) & 63];
      dst[out++] = n > 1 ? g_alphabet[(v >> 6) & 63] : '=';
      dst[out++] = n > 2 ? g_alphabet[v & 63] : '=';
    }

  if (null_terminate)
    {
      dst[out] = '\0';
    }

  return out;
}

/****************************************************************************
 * Name: value_of
 ****************************************************************************/

static int value_of(char c)
{
  if (c >= 'A' && c <= 'Z')
    {
      return c - 'A';
    }

  if (c >= 'a' && c <= 'z')
    {
      return c - 'a' + 26;
    }

  if (c >= '0' && c <= '9')
    {
      return c - '0' + 52;
    }

  if (c == '+')
    {
      return 62;
    }

  if (c == '/')
    {
      return 63;
    }

  return -1;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: base64_decode
 ****************************************************************************/

int base64_decode(const char *str, char *dst)
{
  uint32_t acc = 0;
  int bits = 0;
  int out = 0;

  for (; *str != '\0' && *str != '='; str++)
    {
      int v = value_of(*str);

      if (v < 0)
        {
          return -1;
        }

      acc = (acc << 6) | (uint32_t)v;
      bits += 6;
      if (bits >= 8)
        {
          bits -= 8;
          dst[out++] = (char)((acc >> bits) & 0xff);
        }
    }

  return out;
}
