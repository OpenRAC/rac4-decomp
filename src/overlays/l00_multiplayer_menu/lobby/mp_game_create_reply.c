#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void net_game_set_world_id(s32 val);
extern void net_set_game_creator(u8 val);
extern u8 *mp_session;

/* Reply callback for a game create request: on failure records an error code (0x35, 3 or 0x34),
   on success stores the new world id. Either way it ends the wait. */
void mp_game_create_reply(void *reply)
{
  u8 *lobby = mp_session;
  s32 code = *((s32 *) (((u8 *) reply) + 0x18));
  s32 new_var;
  u8 *game = *((u8 **) (lobby + 0x48));
  u8 *new_var2;
  s32 error;
  if (code != 0)
  {
    switch (code)
    {
      case -0x3CF:
        error = 0x35;
        break;

      case -0x3C7:
        error = 3;
        break;

      default:
        error = 0x34;
        break;

    }

    new_var = error;
    *((s32 *) (lobby + 0x10)) = new_var;
    if ((*((s32 *) (lobby + 0x14))) == 0)
    {
      if (code || lobby)
      {
        *((s32 *) (lobby + 0x14)) = error;
      }
      else
      {
        *((s32 *) (lobby + 0x14)) = error;
      }
    }
  }
  else
  {
    net_game_set_world_id(*((s32 *) ((new_var2 = (u8 *) reply) + 0x1C)));
    net_set_game_creator(1);
  }
  game[1] = 0;
}
