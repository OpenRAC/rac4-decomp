/* cflags: @ee29 -O2 -G0 -fno-cse-skip-blocks */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void mp_lobby_refresh_deadline_start();
extern s32 mp_session;
extern u8 mp_lobby_slots[];

/* For event 2, when we lead the lobby, empties the slot of the player who sent the message.
   Returns 2. */
s32 mp_lobby_on_player_left(s32 event, void *message)
{
  u8 *rec;
  u8 *end;
  s32 temp_v0;
  s64 var_a2;
  s32 var_v1;
  int new_var;
  var_v1 = 1;
  if (event == 2)
  {
    rec = (u8 *) (*((s32 *) mp_lobby_slots));
    if ((~((s32) rec)) == 0)
    {
      var_v1 = 0;
    }
    new_var = -1;
    if (var_v1 != 0)
    {
      var_v1 = mp_session;
      temp_v0 = *(*((s32 **) (((u8 *) var_v1) + 0x34)));
      var_a2 = 0;
      if (temp_v0 != new_var)
      {
        s32 eq = temp_v0 == ((s32) rec);
        var_a2 = eq;
      }
      if ((var_a2 & 0xFF) != 0)
      {
        rec = (u8 *) mp_lobby_slots; end = rec + 0xDC; while (((s32) rec) < ((s32) end)) { if ((*((s32 *) rec)) == *((s32 *) (((u8 *) message) + 8))) { *((s32 *) rec) = -1; mp_lobby_refresh_deadline_start(rec); break; } rec += 0x2C; }
      }
    }
    var_v1 = 2;
  }
  return var_v1;
}
