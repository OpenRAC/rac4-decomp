/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/level_00.h"

extern void func_0070B500(void *, s32 *);
extern void func_L00_00710080(void);
extern u8 *mp_session;
extern u8 D_172160[];

/* Resets the menu state block at D_172160 and copies one word from the object at `mp_session` + 0x60. */
void func_L00_00718508(void)
{
  u8 *obj;
  s32 *src;
  s32 *new_var;
  s32 *new_var2;
  s32 new_var3;
  u8 *new_var4;
  int new_var5;
  u8 *b;
  obj = mp_session;
  src = *((s32 **) (obj + 0x60));
  b = D_172160;
  new_var4 = b + 0xD8;
  new_var2 = b + 0x34;
  new_var5 = -1;
  do
  {
    if (1)
    {
      *((s32 *) new_var4) = -1;
    }
    *((s32 *) new_var2) = -1;
    b[0xFE] = 0;
  }
  while (0);
  *((s32 *) (b + 0x11C)) = new_var5;
  new_var2 = (s32 *) (b + 0x128);
  b[0x120] = 0;
  b[0xFD] = 0;
  b[0xDC] = 0;
  new_var3 = *src;
  b[0x2D5] = 0;
  *new_var2 = new_var3;
  new_var = src;
  func_0070B500(obj, new_var);
  func_L00_00710080();
}
