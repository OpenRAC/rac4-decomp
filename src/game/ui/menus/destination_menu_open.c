#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
extern s32 star_map_get_screen(s32);
extern void gui_id_base_reset(s32);
extern void gui_queue_screen(s32);
extern void ui_play_sound(s32);
extern s32 star_map_menus_short[];
u8 D_0021F939 = 0;
u8 D_0021F93A_pad = 0;
u8 D_0021F93B = 0;
/* Opens the menu for context `context`: activates its screen, plays sound 5 unless one of two flag
   bytes is set, and sets bit 1 of the menu record's flags. */
void destination_menu_open(s32 context) {
    s32 *menu;
    s32 previous_context = gui_context_current();
    gui_context_select(context);
    gui_id_base_reset(star_map_get_screen(context));
    gui_queue_screen(star_map_get_screen(context));
    gui_context_select(previous_context);
    if (D_0021F939 == 0) {
        if (D_0021F93B == 0) ui_play_sound(5);
    }
    menu = (s32 *)((context * 0x258) + (s32)&star_map_menus_short[0]);
    menu[1] |= 2;
}
