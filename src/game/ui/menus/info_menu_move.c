#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

// Call different function based on argument if condition met, modify structure field
extern void ui_play_sound(s32);
extern s32 gui_context_current(void);
extern void ui_list_select_next(void *);
extern void ui_list_select_previous(void *);
extern s32 info_menus_short[];

/* Moves the selection of the description list when it has at least two rows (nonzero argument
   picks `ui_list_select_previous`, zero `ui_list_select_next`), plays the move sound and marks dirty bit 2. */
void info_menu_move(s32 direction) {
    s32 *page;
    void *list;
    s32 player;
    
    player = gui_context_current();
    page = (s32 *)((player * 0x114) + (s32)&info_menus_short[0]);
    list = (u8 *)page + 0xA8;
    
    if (*(s32 *)((u8 *)list + 0x50) >= 2) {
        if (direction != 0) {
            ui_list_select_previous(list);
        } else {
            ui_list_select_next(list);
        }
        ui_play_sound(0);
        *((s32 *)page + 2) = *((s32 *)page + 2) | 2;
    }
}
