#include "common.h"

extern void func_00161118(s32 val);
extern void func_00161330(u8 val);
extern u8 *D_002233A4;

// Handles a result code: sets the pending message ids, or fires the default calls; clears a flag.
void func_L00_0076F200(void *arg0)
{
  u8 *d = D_002233A4;
  s32 code = *((s32 *) (((u8 *) arg0) + 0x18));
  s32 new_var;
  u8 *s0 = *((u8 **) (d + 0x48));
  u8 *new_var2;
  s32 v;
  if (code != 0)
  {
    switch (code)
    {
      case -0x3CF:
        v = 0x35;
        break;

      case -0x3C7:
        v = 3;
        break;

      default:
        v = 0x34;
        break;

    }

    new_var = v;
    *((s32 *) (d + 0x10)) = new_var;
    if ((*((s32 *) (d + 0x14))) == 0)
    {
      if (code || d)
      {
        *((s32 *) (d + 0x14)) = v;
      }
      else
      {
        *((s32 *) (d + 0x14)) = v;
      }
    }
  }
  else
  {
    func_00161118(*((s32 *) ((new_var2 = (u8 *) arg0) + 0x1C)));
    func_00161330(1);
  }
  s0[1] = 0;
}
