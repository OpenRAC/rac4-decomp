#include "common.h"

s32 D_00220A28 = 0;

typedef void (*Fn)(void *, s32, s32);

/* Replaces the current object in D_00220A28: tells the old one through its method at 0x20 and
   then the new one, and returns the old one. */
void *func_L00_0070A0C8(void *object)
{
  s32 old;
  void *new_var2;
  void *previous;
  unsigned char new_var;
  void *v1;
  old = D_00220A28;
  previous = (void *) ((s32) old);
  new_var = 1;
  if (0 != previous)
  {
    ((Fn) (*((u32 *) (((u8 *) (*((void **) (((u8 *) previous) + 0x58)))) + 0x20))))(previous, new_var, 0);
  }
  new_var2 = object;
  if (new_var2 != 0)
  {
    v1 = *((void **) (((u8 *) object) + 0x58));
    ((Fn) (*((u32 *) (((u8 *) v1) + 0x20))))(object, new_var, 0);
  }
  D_00220A28 = (s32) object;
  return previous;
}
