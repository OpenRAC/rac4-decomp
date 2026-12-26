#include "common.h"
#include "names/levels.h"
void ui_player_open_menu_page(s32, s32);            /* extern */

/* Calls `ui_player_open_menu_page` with the value returned by the hero's method at +0x4C of its +0x14
   table, and 0x10. */
void interact_prompt_object_use(s32 moby, s32 hero_index, void *hero) {
    ui_player_open_menu_page((*(s32 (**)(void *))((u8 *)((*(void **)((u8 *)(hero) + 0x14))) + 0x4C))(hero), 0x10);
}
