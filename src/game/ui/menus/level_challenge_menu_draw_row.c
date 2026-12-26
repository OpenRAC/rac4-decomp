#include "common.h"
#include "names/game.h"

extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 level_challenge_menu_row_color(void *arg0);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_element_set_text(u32, s32);
extern void gui_element_set_color(s32, s32);
extern s32 gui_element_set_image_index(u32 id, s32 amount);

/* Refreshes a menu entry's labels and colour from its item record. */
void level_challenge_menu_draw_row(u8 *arg0, u8 *row, s32 arg2)
{
    s32 *list;
    u8 *entry;
    s32 label;

    list = (s32 *)(row + 4);
    entry = *(u8 **)(row + 8);
    label = ui_id_offset(list, 2);
    gui_element_set_text(label, text_get(*(s32 *)(entry + 4)));
    if (entry[0xC] != 0) {
        gui_element_set_visible(ui_id_offset(list, 3), 1);
        gui_element_set_image_index(ui_id_offset(list, 3), 0x754A);
    } else {
        gui_element_set_visible(ui_id_offset(list, 3), 0);
    }
    if (arg2 == *(s32 *)(arg0 + 0x54)) {
        gui_element_set_color(ui_id_offset((s32 *)(row + 4), 2), 0x80D0D0D0);
    } else {
        label = ui_id_offset((s32 *)(row + 4), 2);
        gui_element_set_color(label, level_challenge_menu_row_color(entry));
    }
}
