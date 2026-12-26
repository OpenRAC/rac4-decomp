#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x24];
} TypeItem;

typedef struct {
    u8 pad0[0x54];
    s32 selected_row;
    u8 pad58[0x3C];
    u8 lists_vehicles;
} VendorMenu;

typedef struct {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0x404];
    TypeItem items[0x40];
    u8 padD0C[0x600];
    VendorMenu list;
} TypePanel;

extern void ui_boxes_set_count(s32 param, s32 count);
extern void ui_list_clear_rows(void *arg0);
extern void ui_list_set_selected(void *list, s32 index);
extern void ui_list_insert_row(void *arg0, s32 arg1, s32 arg2);
extern s32 vendor_fill_item_list(void *arg0, s32 arg1, s32 arg2, s32 arg3);

extern TypePanel vendor_menu_short;

/* Rebuild the panel item list, clamping selection and updating status flags. */
void vendor_menu_rebuild_list(void)
{
    VendorMenu *l;
    s32 sel;
    s32 n;
    s32 i;

    l = &vendor_menu_short.list;
    sel = l->selected_row;
    ui_list_clear_rows(l);
    n = vendor_fill_item_list(vendor_menu_short.items, 0x40, l->lists_vehicles, 0);
    if (n > 0) {
        for (i = 0; i < n; i++) {
            ui_list_insert_row(&vendor_menu_short.list, (s32)&vendor_menu_short.items[i], -1);
        }
        if (sel > n - 1) {
            sel = n - 1;
        }
        if (sel < 0) {
            sel = 0;
        }
        ui_list_set_selected(&vendor_menu_short.list, sel);
        ui_boxes_set_count(0, 1);
    } else {
        ui_boxes_set_count(0, 0);
    }
    vendor_menu_short.flags &= ~1;
    vendor_menu_short.flags |= 2;
}
