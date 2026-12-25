/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
/* Writes a packed IPv4 address as dotted decimal text, least significant byte first. */
void dme_print_ipv4(u8 *out, u32 address)
{
  u32 i;
  u32 octet;
  if (out != ((void *) 0))
  {
    i = 0;
    do
    {
      if (i != 0)
      {
        *(out++) = 0x2E;
      }
      octet = address & 0xFF;
      address >>= 8;
      if (octet >= 100U)
      {
        *(out++) = (octet / 100U) + 0x30;
        octet %= 100U;
        goto tens;
      }
      if (octet >= 10U)
      {
        tens:
        *(out++) = (octet / 10U) + 0x30;

        octet %= 10U;
      }
      i++;
      *(out++) = octet + 0x30;
    }
    while (i < 4U);
    *out = 0;
  }
}
