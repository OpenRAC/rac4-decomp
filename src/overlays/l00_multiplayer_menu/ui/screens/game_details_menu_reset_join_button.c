#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005C9F50(s32);
void mp_screen_set_selection(void *, s32, s32);

/* Turns the join button of the game details menu on again, gives it back its label (0xF8C) and selects it. */
void game_details_menu_reset_join_button(void *arg0)
{
    u8 *vt;

    ((void (**)(void *, s32, s32))(*(u8 **)(*(u8 **)((u8 *)arg0 + 0x128) + 0x58) + 0x20))[0](*(u8 **)((u8 *)arg0 + 0x128), 4, 0);
    vt = *(u8 **)(*(u8 **)((u8 *)arg0 + 0x128) + 0x58);
    ((void (**)(void *, s32))(vt + 0x28))[0](*(u8 **)((u8 *)arg0 + 0x128), func_L00_005C9F50(0xF8C));
    mp_screen_set_selection(arg0, 0x1E, 0);
}
