/* cflags: -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
/* C adapted from RAC4 `pause_menu_open_av_options`; field/category differences measured from retail. */

extern s32 gui_context_current(void);
extern s32 ui_list_get_selection(s32);
/* The callee reads two arguments (index, value); these callers also pass a third that the callee overwrites, so it is declared without a parameter list. */
extern void ui_menu_push_page();

typedef struct {
    u8 enabled;
    u8 pad1[3];
    s32 label;
    s32 callback;
} PauseMenuItem;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fourth_page_selection;
    s32 f10;
    u8 pad14[0x194 - 0x14];
    PauseMenuItem items[8];
    s32 item_count;
} PauseMenuState;

extern PauseMenuState pause_menu_states[];
/* Store the player owner handle in its retail field and register the category. */
void pause_menu_open_picture_gallery(void) {
    s32 idx = gui_context_current();
    s32 val = ui_list_get_selection(idx);
    s32 off = idx * 0x1F8;
    pause_menu_states[idx].fourth_page_selection = val;
    ui_menu_push_page(idx, 0x19, off);
}
