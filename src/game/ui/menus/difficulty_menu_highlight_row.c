#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 box_element;
    s32 label_element;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Entry;

extern void ui_box_set_rect_from_element(s32 param_a, s32 param_b, s32 source, s32 mode);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_context_current(void);
extern Entry difficulty_menu_entries[];
extern s32 difficulty_menu_row_widgets[5][5];
extern s32 difficulty_menu_gui_short;

// Sets 0x80D0D0D0 on entry arg0's handle, 0x8020F0F0 on each of its row's handles, then calls `ui_box_set_rect_from_element`.
void difficulty_menu_highlight_row(s32 arg0) {
    s32 i;
    s32 *p;

    gui_element_set_color(ui_id_offset(&difficulty_menu_gui_short, difficulty_menu_entries[arg0].label_element), 0x80D0D0D0);
    p = difficulty_menu_row_widgets[arg0];
    for (i = 4; i >= 0; i--) {
        gui_element_set_color(ui_id_offset(&difficulty_menu_gui_short, *p++), 0x8020F0F0);
    }
    ui_box_set_rect_from_element(gui_context_current(), 3, ui_id_offset(&difficulty_menu_gui_short, difficulty_menu_entries[arg0].box_element), 0);
}
