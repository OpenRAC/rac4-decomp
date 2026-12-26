#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 shop_menu_widgets_short;
extern s32 shop_menu_short[];
extern void asset_cache_release_handle(s32);
extern void ui_menu_enter_pending_page(s32);
extern void ui_box_detach(s32, s32, s32, s32);
extern void shop_menu_release(void);

// Tear down the single entry: run `ui_box_detach` with the key `shop_menu_widgets_short` and
// `shop_menu_release`, release (`asset_cache_release_handle`) and clear the handles at +0x138C,
// +0x1390, +0x1394 and +0x139C of `shop_menu_short`, then run `ui_menu_enter_pending_page`.
void shop_menu_shutdown(void) {
    ui_box_detach(0, 0, shop_menu_widgets_short, 0);
    shop_menu_release();
    if (shop_menu_short[0x138C / 4] != 0) {
        asset_cache_release_handle(shop_menu_short[0x138C / 4]);
        shop_menu_short[0x138C / 4] = 0;
    }
    if (shop_menu_short[0x1390 / 4] != 0) {
        asset_cache_release_handle(shop_menu_short[0x1390 / 4]);
        shop_menu_short[0x1390 / 4] = 0;
    }
    if (shop_menu_short[0x1394 / 4] != 0) {
        asset_cache_release_handle(shop_menu_short[0x1394 / 4]);
        shop_menu_short[0x1394 / 4] = 0;
    }
    if (shop_menu_short[0x139C / 4] != 0) {
        asset_cache_release_handle(shop_menu_short[0x139C / 4]);
        shop_menu_short[0x139C / 4] = 0;
    }
    ui_menu_enter_pending_page(0);
}
