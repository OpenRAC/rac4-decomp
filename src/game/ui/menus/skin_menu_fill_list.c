#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x14];
    s32 name_text;
    u8 pad18[0xC];
} VendorItem;

typedef struct {
    u8 pad0[0x54];
    s32 selected_index;
} UiList;

typedef struct {
    s32 f0;
    s32 flags;
    u8 pad8[0x404];
    VendorItem items[0x40];
    u8 padD0C[0x600];
    UiList list;
} SkinMenu;

extern void ui_boxes_set_count(s32 param, s32 count);
extern void ui_list_clear_rows(void *arg0);
extern void ui_list_set_selected(void *list, s32 index);
extern void ui_list_insert_row(void *arg0, s32 arg1, s32 arg2);
extern s32 vendor_fill_item_list(void *arg0, s32 arg1, s32 arg2, s32 arg3);

extern s32 is_online_game;
extern s32 D_0021EDD8;
extern SkinMenu skin_menu_short;

/* Rebuilds the list in `skin_menu_short`.f130C from entries fetched via `vendor_fill_item_list` and updates status flags. */
void skin_menu_fill_list(void) {
    UiList *list = &skin_menu_short.list;
    s32 saved;
    s32 count;
    s32 i;

    saved = list->selected_index;
    ui_list_clear_rows(list);
    count = vendor_fill_item_list(skin_menu_short.items, 0x40, 0, 1);
    if (count > 0) {
        for (i = 0; i < count; i++) {
            if (skin_menu_short.items[i].name_text != 0x30EB || (is_online_game == 0 && D_0021EDD8 == 1)) {
                ui_list_insert_row(&skin_menu_short.list, (s32)&skin_menu_short.items[i], -1);
            }
        }
        if (saved > count - 1) {
            saved = count - 1;
        }
        if (saved < 0) {
            saved = 0;
        }
        ui_list_set_selected(&skin_menu_short.list, saved);
        ui_boxes_set_count(0, 1);
    } else {
        ui_boxes_set_count(0, 0);
    }
    skin_menu_short.flags &= ~1;
    skin_menu_short.flags |= 2;
}
