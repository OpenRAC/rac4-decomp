#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 *mp_session;
u8 *mp_menu_manager = 0;

/* If the current record's flag byte is clear, sets `mp_menu_manager`'s field 0x118 to 7 or 5 and returns 1. */
s32 mp_challenges_screen_check_forced_exit(void)
{
  u8 *rec = *((u8 **) (mp_session + 0x3C));
  s32 r = 0;
  if (rec[0x30] == 0)
  {
    if (-1 == (*((s32 *) rec)))
    {
      *((s32 *) (mp_menu_manager + 0x118)) = 7;
      r = 1;
    }
    else
    {
      *((s32 *) (mp_menu_manager + 0x118)) = 5;
      r = 1;
    }
  }
  return r;
}
