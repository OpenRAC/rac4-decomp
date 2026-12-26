#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_play_sound(s32);
extern void ui_list_select_next(void *);
extern void ui_list_select_previous(void *);
extern s32 gui_context_current(void);
extern s32 model_viewer_menus_short[];

/* Moves the list selection of the model viewer (nonzero argument picks `ui_list_select_previous`, zero
   `ui_list_select_next`), plays the move sound and marks dirty bit 2. */
void model_viewer_menu_move(s32 direction) {
    s32 *page;
    s32 *list;
    s32 row_count;

    page = (s32 *)((gui_context_current() * 0x168) + (s32)model_viewer_menus_short);
    list = (s32 *)((s32)page + 0xE4);
    row_count = *(s32 *)((s32)list + 0x50);

    if (row_count > 0) {
        if (direction != 0) {
            ui_list_select_previous(list);
        } else {
            ui_list_select_next(list);
        }
        ui_play_sound(0);
        page[1] = page[1] | 2;
    }
}
