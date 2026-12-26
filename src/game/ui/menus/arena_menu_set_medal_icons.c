#include "common.h"
#include "names/game.h"

extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index(u32 id, s32 amount);

/* Hides the five medal icons of a row, then, when enabled, shows as many as the count (1 to 5). */
void arena_menu_set_medal_icons(s32 *row, s32 enabled, s32 count) {
    gui_element_set_image_index(ui_id_offset(row + 1, 8), 0x7546);
    gui_element_set_image_index(ui_id_offset(row + 1, 7), 0x7546);
    gui_element_set_image_index(ui_id_offset(row + 1, 6), 0x7546);
    gui_element_set_image_index(ui_id_offset(row + 1, 5), 0x7546);
    gui_element_set_image_index(ui_id_offset(row + 1, 4), 0x7546);
    gui_element_set_visible(ui_id_offset(row + 1, 8), 0);
    gui_element_set_visible(ui_id_offset(row + 1, 7), 0);
    gui_element_set_visible(ui_id_offset(row + 1, 6), 0);
    gui_element_set_visible(ui_id_offset(row + 1, 5), 0);
    gui_element_set_visible(ui_id_offset(row + 1, 4), 0);
    if (enabled != 0) {
        switch (count) {
        case 5:
            gui_element_set_visible(ui_id_offset(row + 1, 4), 1);
        case 4:
            gui_element_set_visible(ui_id_offset(row + 1, 5), 1);
        case 3:
            gui_element_set_visible(ui_id_offset(row + 1, 6), 1);
        case 2:
            gui_element_set_visible(ui_id_offset(row + 1, 7), 1);
        case 1:
            gui_element_set_visible(ui_id_offset(row + 1, 8), 1);
        }
    }
}
