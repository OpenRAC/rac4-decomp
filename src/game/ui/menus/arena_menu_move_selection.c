#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern void ui_list_select_next(void *);
extern void ui_list_select_previous(void *);
extern void ui_play_sound(s32);
extern char arena_menus[];

/* Change the current selection, play its sound and request an update. */
void arena_menu_move_selection(s32 forward)
{
    char *p = arena_menus + gui_context_current() * 0x534;
    char *menu;
    if (forward) {
        menu = p + 0x4C8;
        ui_list_select_next(menu);
    } else {
        menu = p + 0x4C8;
        ui_list_select_previous(menu);
    }
    if (*(s32 *)(menu + 0x50) >= 2)
        ui_play_sound(10);
    else
        ui_play_sound(4);
    *(s32 *)(p + 4) |= 5;
}
