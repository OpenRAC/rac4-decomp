#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

// Call different function based on argument, then modify structure
extern void ui_play_sound(s32);
extern s32 gui_context_current(void);
extern void ui_list_select_next(void *);
extern void ui_list_select_previous(void *);
extern s32 star_map_menus_short[];

/* Steps the current context's menu list one way when backward is set and the other way when not,
   plays sound 9 if the list has entries and sets flag bits 0 and 2. */
void destination_menu_move_cursor(s32 backward) {
    s32 *menu;
    void *list;
    s32 context;
    
    context = gui_context_current();
    menu = (s32 *)((context * 0x258) + (s32)&star_map_menus_short[0]);
    
    if (backward != 0) {
        list = (u8 *)menu + 0x1EC;
        ui_list_select_next(list);
    } else {
        list = (u8 *)menu + 0x1EC;
        ui_list_select_previous(list);
    }
    
    if (*(s32 *)((u8 *)list + 0x50) > 0) {
        ui_play_sound(9);
    }
    
    *((s32 *)menu + 1) = *((s32 *)menu + 1) | 5;
}
