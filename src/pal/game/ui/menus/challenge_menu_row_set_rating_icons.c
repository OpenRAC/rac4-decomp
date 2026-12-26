#include "common.h"
#include "names/pal/game.h"

typedef struct Row {
    s32 unknown;
    s32 group;
} Row;
extern s32 ui_id_offset_pal(s32 *group, s32 index);
extern s32 gui_element_set_image_index(s32 handle, u32 glyph);
extern s32 gui_element_set_visible(s32 handle, s32 enabled);

/* Hides the five icons of a row, then, when arg1 is set, shows as many as arg2 (1 to 5). */
void challenge_menu_row_set_rating_icons(Row *row, s32 enabled, s32 count)
{
    s32 *group = &row->group;

    gui_element_set_image_index(ui_id_offset_pal(group, 8), 0x7546);
    gui_element_set_image_index(ui_id_offset_pal(group, 7), 0x7546);
    gui_element_set_image_index(ui_id_offset_pal(group, 6), 0x7546);
    gui_element_set_image_index(ui_id_offset_pal(group, 5), 0x7546);
    gui_element_set_image_index(ui_id_offset_pal(group, 4), 0x7546);
    gui_element_set_visible(ui_id_offset_pal(group, 8), 0);
    gui_element_set_visible(ui_id_offset_pal(group, 7), 0);
    gui_element_set_visible(ui_id_offset_pal(group, 6), 0);
    gui_element_set_visible(ui_id_offset_pal(group, 5), 0);
    gui_element_set_visible(ui_id_offset_pal(group, 4), 0);
    if (enabled) {
        switch (count) {
        case 5:
            gui_element_set_visible(ui_id_offset_pal(&row->group, 4), 1);
        case 4:
            gui_element_set_visible(ui_id_offset_pal(&row->group, 5), 1);
        case 3:
            gui_element_set_visible(ui_id_offset_pal(&row->group, 6), 1);
        case 2:
            gui_element_set_visible(ui_id_offset_pal(&row->group, 7), 1);
        case 1:
            gui_element_set_visible(ui_id_offset_pal(&row->group, 8), 1);
        }
    }
}
