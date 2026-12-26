/* cflags: -Wuninitialized */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 *mp_session;
extern s32 online_session_state_short[];
extern char mp_lobby_list_empty_label_l00[];
extern s32 mp_game_join(u8 *, s32, char *, s32, s32, s32, s32);

/* Asks the online object at session offset 0x48 to join the entry with the given id, with an
   empty password text, and returns the result; also sets a flag in the net state. */
s32 lobby_list_menu_join(void *menu, s32 entry_id)
{
    u8 *lobby_service = *(u8 **)(mp_session + 0x48);

    online_session_state_short[5] = 1;
    return mp_game_join(lobby_service, entry_id, mp_lobby_list_empty_label_l00, 0, 0, 0, -1);
}
