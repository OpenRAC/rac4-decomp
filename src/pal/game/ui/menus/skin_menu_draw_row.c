#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Item {
    s32 kind;
    s32 id;
    s32 cost;
    s32 unknownC;
    s32 unknown10;
    s32 label;
    s32 unknown18;
    s32 unknown1C;
    s32 enabled;
} Item;
typedef struct Row {
    s32 unknown;
    s32 group;
    Item *item;
} Row;
typedef struct List {
    u8 pad00[0x54];
    s32 selected;
} List;

extern char skin_menu_row_price_texts[];
extern u8 skin_menu_list[];
extern s32 ui_id_offset_pal(s32 *group, s32 index);
extern s32 gui_element_set_visible(s32 handle, s32 enabled);
extern const char *text_get(s32 label);
extern s32 gui_element_set_text(s32 handle, const char *text);
extern s32 gui_element_set_image_index(s32 handle, u32 value);
extern s32 mission_points_earned(void);
extern void text_format_signed_number(char *text, s32 value, s32 sign);
extern s32 gui_element_set_color(s32 handle, u32 color);

/* Row callback of the skin list: kind 0 shows a heading; other rows show name (or a locked
   string when points are short), price or a free label, greyed when disabled and highlighted
   when selected. */
void skin_menu_draw_row(List *list, Row *row, s32 index)
{
    Item *item = row->item;
    s32 handle;
    s32 *group;
    char *text;

    gui_element_set_visible(ui_id_offset_pal(&row->group, 6), item->kind == 0);
    gui_element_set_visible(ui_id_offset_pal(&row->group, 2), item->kind != 0);
    if (item->kind == 0) {
        handle = ui_id_offset_pal(&row->group, 7);
        gui_element_set_text(handle, text_get(item->label));
        return;
    }
    gui_element_set_image_index(ui_id_offset_pal(&row->group, 4), 0x7546);
    if (mission_points_earned() >= item->cost) {
        handle = ui_id_offset_pal(&row->group, 3);
        gui_element_set_text(handle, text_get(item->label));
    } else {
        handle = ui_id_offset_pal(&row->group, 3);
        gui_element_set_text(handle, text_get(0x16F));
    }
    if (item->cost == 0) {
        handle = ui_id_offset_pal(&row->group, 5);
        group = &row->group;
        gui_element_set_text(handle, text_get(0x30DC));
    } else {
        text = (char *)((u32)skin_menu_row_price_texts + (u32)index * 16u);
        group = &row->group;
        text_format_signed_number(text, item->cost, 0);
        gui_element_set_text(ui_id_offset_pal(group, 5), text);
    }
    if (item->enabled != 0) {
        gui_element_set_color(ui_id_offset_pal(group, 4), 0x80808080u);
        gui_element_set_color(ui_id_offset_pal(group, 3), 0x80808080u);
        if (item->cost == 0)
            gui_element_set_color(ui_id_offset_pal(group, 5), 0x8040D0D0u);
        else
            gui_element_set_color(ui_id_offset_pal(group, 5), 0x80D0D0D0u);
    } else {
        gui_element_set_color(ui_id_offset_pal(group, 4), 0x80404040u);
        gui_element_set_color(ui_id_offset_pal(group, 3), 0x80404040u);
        gui_element_set_color(ui_id_offset_pal(group, 5), 0x80404080u);
    }
    if (list->selected == index) {
        gui_element_set_color(ui_id_offset_pal(group, 4), 0x80D0D0D0u);
        gui_element_set_color(ui_id_offset_pal(group, 3), 0x80D0D0D0u);
    }
    if (item->label == 0x30EB && *(s32 *)(skin_menu_list + 0x94) == 0 && mission_points_earned() >= item->cost)
        gui_element_set_color(ui_id_offset_pal(group, 3), 0x807B00C9u);
}
