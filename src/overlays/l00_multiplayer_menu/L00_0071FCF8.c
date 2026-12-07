#include "common.h"

extern u8 *D_002233A4;
u8 *D_00220D14 = 0;

/* If the current record's flag byte is clear, sets D_00220D14's field 0x118 to 7 or 5 and returns 1. */
s32 func_L00_0071FCF8(void)
{
  u8 *rec = *((u8 **) (D_002233A4 + 0x3C));
  s32 r = 0;
  if (rec[0x30] == 0)
  {
    if (-1 == (*((s32 *) rec)))
    {
      *((s32 *) (D_00220D14 + 0x118)) = 7;
      r = 1;
    }
    else
    {
      *((s32 *) (D_00220D14 + 0x118)) = 5;
      r = 1;
    }
  }
  return r;
}
