#include "pal/resident_selection_menu.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 shop_item_is_unlocked(PalSelectionData *), gui_context_current_pal(void);
extern const char *text_get(s32);
extern void vendor_menu_buy_confirmed(s32), ui_play_sound(s32), ui_message_box_open(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);

/* Handles confirm on the selected shop item: buys it at once when the count is 0 or less or the
   kind is 1, asks first otherwise, and plays sound 4 if `shop_item_is_unlocked` refuses. */
void vendor_menu_select_item(void)
{
    if (vendor_menu_list.count) {
        PalSelectionData *d = pal_selected_item(&vendor_menu_list)->data;
        if (shop_item_is_unlocked(d)) {
            if (d->count <= 0 || d->kind == 1)
                vendor_menu_buy_confirmed(1);
            else {
                s32 index = gui_context_current_pal();
                ui_message_box_open(index, text_get(0x8D0), vendor_menu_buy_confirmed, 3, 0, 0, 0, -1.0f);
            }
        } else
            ui_play_sound(4);
    }
}
