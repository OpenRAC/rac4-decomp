#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_screen_init(s32 *p, s32 a, s32 b, s32 c, s32 d, s32 e);
extern void shop_menu_init(void);
extern void shop_menu_shutdown(void);
extern void shop_menu_update(void);
extern u8 shop_menu_screen[];
s32 shop_menu_screen_initialized = 0;
// On first call register the block `shop_menu_screen` through `gui_screen_init` with three callbacks, then return its address.
void *shop_menu_get_screen(void) {
    if (shop_menu_screen_initialized == 0) {
        gui_screen_init((s32 *)shop_menu_screen, (s32)shop_menu_init, (s32)shop_menu_shutdown, (s32)shop_menu_update, 0, 0);
        shop_menu_screen_initialized = 1;
    }
    return shop_menu_screen;
}
