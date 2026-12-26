/* cflags: -Wuninitialized */
#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/profile_001721E0.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern char mp_lobby_list_empty_label_l00[];

/* Asks the online object at session offset 0x48 to join the entry with the given id, with an
   empty password text, and returns the result; also sets a flag in the net state. */
s32 lobby_list_menu_join(PalMultiplayerMenu *menu, s32 entry_id)
{
    u8 *state = *(u8 **)((u8 *)mp_session_pal + 0x48);

    online_session_state_pal.f14 = 1;
    return mp_game_join(state, entry_id, mp_lobby_list_empty_label_l00, 0, 0, 0, -1);
}
