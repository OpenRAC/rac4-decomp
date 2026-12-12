/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
void func_01EA91C0(u8 *p, u32 val)
{
  u32 i;
  u32 c;
  if (p != ((void *) 0))
  {
    i = 0;
    do
    {
      if (i != 0)
      {
        *(p++) = 0x2E;
      }
      c = val & 0xFF;
      val >>= 8;
      if (c >= 100U)
      {
        *(p++) = (c / 100U) + 0x30;
        c %= 100U;
        goto tens;
      }
      if (c >= 10U)
      {
        tens:
        *(p++) = (c / 10U) + 0x30;

        c %= 10U;
      }
      i++;
      *(p++) = c + 0x30;
    }
    while (i < 4U);
    *p = 0;
  }
}
