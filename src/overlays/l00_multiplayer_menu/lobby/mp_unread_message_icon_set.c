#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 mp_unread_message_icon = 0;

typedef void (*Fn)(void *, s32, s32);

/* Replaces the current object in `mp_unread_message_icon`: tells the old one through its method at 0x20 and
   then the new one, and returns the old one. */
void *mp_unread_message_icon_set(void *object)
{
  s32 old;
  void *new_var2;
  void *previous;
  unsigned char new_var;
  void *v1;
  old = mp_unread_message_icon;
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
  mp_unread_message_icon = (s32) object;
  return previous;
}
