#include "common.h"

s32 D_00220A28 = 0;

typedef void (*Fn)(void *, s32, s32);

void *func_L00_0070A0C8(void *arg0)
{
  s32 old;
  void *new_var2;
  void *s1;
  unsigned char new_var;
  void *v1;
  old = D_00220A28;
  s1 = (void *) ((s32) old);
  new_var = 1;
  if (0 != s1)
  {
    ((Fn) (*((u32 *) (((u8 *) (*((void **) (((u8 *) s1) + 0x58)))) + 0x20))))(s1, new_var, 0);
  }
  new_var2 = arg0;
  if (new_var2 != 0)
  {
    v1 = *((void **) (((u8 *) arg0) + 0x58));
    ((Fn) (*((u32 *) (((u8 *) v1) + 0x20))))(arg0, new_var, 0);
  }
  D_00220A28 = (s32) arg0;
  return s1;
}
