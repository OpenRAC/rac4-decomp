/* cflags:  -Wuninitialized -Wreturn-type */
#include "pal/decomp.h"
typedef long long s128; typedef unsigned long long u128;
extern int D_002224F4;
/* In state 0, sets the word at +0x18 of each of up to four table records named in the vars. */
void func_L06_004C8768(void *moby) {
  s32 *vars;
  s32 *slot;
  s32 index;
  s32 i;
  vars = *((s32 **) (((u8 *) moby) + 0xAC));
  if ((*((u8 *) (((u8 *) moby) + 0x20))) == 0)
  {
    slot = vars;
    for (i = 0; i < 4; i++)
    {
      index = *slot;
      if (index != (-1))
      {
        *((s32 *) (((u8 *) (D_002224F4 + (index << 5))) + 0x18)) = 1;
      }
      slot += 1;
    }

  }
}
