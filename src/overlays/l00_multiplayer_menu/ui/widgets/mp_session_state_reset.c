/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_0070B500(void *, s32 *);
extern void mp_lobby_session_slots_clear(void);
extern u8 *mp_session;
extern u8 online_session_state_short[];

/* Resets the menu state block at `online_session_state_short` and copies one word from the object at `mp_session` + 0x60. */
void mp_session_state_reset(void)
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
  b = online_session_state_short;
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
  mp_lobby_session_slots_clear();
}
