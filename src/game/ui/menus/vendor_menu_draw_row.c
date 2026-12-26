#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 kind;
    s32 f4;
    s32 price;
    s32 fC;
    s32 f10;
    s32 name_string;
    s32 icon;
    s32 f1C;
    s32 available;
} VendorItem;
typedef struct {
    s32 f0;
    s32 menu;
    VendorItem *data;
} UiListRow;
typedef struct {
    char pad[0x54];
    s32 index;
} List;

extern s32 text_get(s32);
extern void text_format_signed_number(void *, s32, s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_visible(u32, s32), gui_element_set_text(u32, const char *), gui_element_set_color(u32, u32);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern char vendor_menu_row_price_texts[][16];

/* Fills one shop list row: a heading (first word 0) shows its title; an item shows its name,
   icon and price or string 0x30DC, greyed when word 0x20 is 0 and highlighted when selected. */
void vendor_menu_draw_row(List *list, UiListRow *item, s32 index)
{
    VendorItem *data = item->data;

    gui_element_set_visible(ui_id_offset(&item->menu, 7), data->kind == 0);
    gui_element_set_visible(ui_id_offset(&item->menu, 2), data->kind != 0);
    if (data->kind == 0) {
        gui_element_set_text(ui_id_offset(&item->menu, 8), (const char *)text_get(data->name_string));
        return;
    }
    gui_element_set_image_index(ui_id_offset(&item->menu, 5), 30004);
    gui_element_set_text(ui_id_offset(&item->menu, 3), (const char *)text_get(data->name_string));
    if (data->icon > 0) {
        gui_element_set_visible(ui_id_offset(&item->menu, 4), 1);
        gui_element_set_image_index(ui_id_offset(&item->menu, 4), data->icon);
    } else {
        gui_element_set_visible(ui_id_offset(&item->menu, 4), 0);
    }
    if (data->price == 0) {
        gui_element_set_text(ui_id_offset(&item->menu, 6), (const char *)text_get(0x30DC));
    } else {
        char *buf = vendor_menu_row_price_texts[index];
        text_format_signed_number(buf, data->price, 0);
        gui_element_set_text(ui_id_offset(&item->menu, 6), buf);
    }
    if (data->available != 0) {
        gui_element_set_color(ui_id_offset(&item->menu, 5), 0x80808080);
        gui_element_set_color(ui_id_offset(&item->menu, 4), 0x80808080);
        gui_element_set_color(ui_id_offset(&item->menu, 3), 0x80808080);
        if (data->price == 0) {
            gui_element_set_color(ui_id_offset(&item->menu, 6), 0x8040D0D0);
        } else {
            gui_element_set_color(ui_id_offset(&item->menu, 6), 0x80D0D0D0);
        }
    } else {
        gui_element_set_color(ui_id_offset(&item->menu, 5), 0x80404040);
        gui_element_set_color(ui_id_offset(&item->menu, 4), 0x80404040);
        gui_element_set_color(ui_id_offset(&item->menu, 3), 0x80404040);
        gui_element_set_color(ui_id_offset(&item->menu, 6), 0x80404080);
    }
    if (list->index == index) {
        gui_element_set_color(ui_id_offset(&item->menu, 5), 0x80D0D0D0);
        gui_element_set_color(ui_id_offset(&item->menu, 3), 0x80D0D0D0);
        gui_element_set_color(ui_id_offset(&item->menu, 4), 0x80D0D0D0);
    }
}
