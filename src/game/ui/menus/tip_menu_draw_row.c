#include "common.h"
#include "names/game.h"

extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 tip_menu_row_color(u8 *arg0);
extern s32 tip_get_title_text_id(s32 i);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_element_set_color(s32 handle, u32 value);

/* Row callback of the tip list: sets the row's title text and colors it, highlighted when it is
   the selected row. */
void tip_menu_draw_row(u8 *list, u8 *row, s32 arg2) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 *temp_s3;
    u8 *temp_s4;

    temp_s3 = (s32 *)(row + 4);
    temp_s4 = *(u8 **)(row + 8);
    temp_s0 = ui_id_offset(temp_s3, 2);
    gui_element_set_text(temp_s0, text_get(tip_get_title_text_id(*(s32 *)(temp_s4 + 8))));
    if (arg2 == *(s32 *)(list + 0x54)) {
        gui_element_set_color(ui_id_offset(temp_s3, 2), 0x80D0D0D0);
    } else {
        temp_s0_2 = ui_id_offset(temp_s3, 2);
        gui_element_set_color(temp_s0_2, tip_menu_row_color(temp_s4));
    }
}
