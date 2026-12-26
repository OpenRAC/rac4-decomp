#include "pal/resident_selection_menu.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 vendor_buy_item(PalSelectionData *, s32, s32);
extern void ui_play_sound(s32);

/* Apply the selected item and update the menu flags. */
void vendor_menu_buy_confirmed(s32 confirmed)
{
    PalSelectionItem *item;
    PalSelectionData *data;

    if (confirmed == 0) {
        return;
    }
    item = pal_selected_item(&vendor_menu_list);
    data = item->data;
    vendor_buy_item(data, -1, 0);
    vendor_menu.mark13A9 = 1;
    vendor_menu.mark13A8 = 1;
    vendor_menu.dirty |= 5;
    if (data->kind == 1) {
        ui_play_sound(0x38);
    } else if (data->kind == 2) {
        ui_play_sound(0x3A);
    } else {
        ui_play_sound(0x21);
    }
    if (((u32)data->kind - 4) < 2) {
        vendor_menu.flag = 1;
    }
}
