#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 unknown0[0x54];
    s32 selected;
    u8 unknown58[8];
} List;

typedef struct {
    u8 rows[0x40][0x24];
    u8 unknown900[0x600];
    List list;
} ShopMenu;

typedef struct {
    s32 f0;
    s32 flags;
    u8 unknown8[0x404];
} ShopMenuState;

extern ShopMenu shop_menu_item_list;
extern ShopMenuState shop_menu;
extern void ui_list_clear_rows_ntsc(List *list);
extern s32 vendor_fill_item_list(void *rows, s32 max, s32 a2, s32 a3);
extern void ui_list_insert_row(void *list, s32 row, s32 slot);
extern void ui_list_set_selected(List *list, s32 index);
extern void ui_boxes_set_count_ntsc(s32 param, s32 count);

/* Refills the list from up to 0x40 rows of 0x24 bytes, restores the clamped selection, and marks the state dirty. */
void shop_menu_fill_list(void) {
    List *list = &shop_menu_item_list.list;
    s32 selected = list->selected;
    s32 count;
    s32 i;

    ui_list_clear_rows_ntsc(list);
    count = vendor_fill_item_list(shop_menu_item_list.rows, 0x40, 1, 0);
    if (count > 0) {
        for (i = 0; i < count; i++) {
            ui_list_insert_row(&shop_menu_item_list.list, (s32)shop_menu_item_list.rows[i], -1);
        }
        if (count - 1 < selected) {
            selected = count - 1;
        }
        ui_list_set_selected(&shop_menu_item_list.list, selected < 0 ? 0 : selected);
        ui_boxes_set_count_ntsc(0, 1);
    } else {
        ui_boxes_set_count_ntsc(0, 0);
    }
    shop_menu.flags = (shop_menu.flags & ~1) | 2;
}
