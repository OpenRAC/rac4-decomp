#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void hud_moby_delete_all(void);
extern s32 hud_moby_get(s32);
extern void ui_play_sound(s32);
extern void shop_menu_show_bot_part(s32, s32, s32);
extern void menu_preview_load_texture_set(s32, s32);
extern void sound_stop_by_index(s32, s32);

extern s32 shop_menu_short[];

/* Small globals accessed through $gp */
s32 D_0021FBB4 = 0;
s32 D_0021FBB0 = 0;

/* Initialize game state. */
void shop_menu_page_close(void) {
    s32 val0;
    s32 val1;

    val0 = hud_moby_get(0);
    val1 = hud_moby_get(1);

    if ((val0 != 0) && (val1 != 0)) {
        shop_menu_show_bot_part(val0, val1, D_0021FBB4);
        menu_preview_load_texture_set(val0, D_0021FBB0);
    }

    shop_menu_short[0] = 1;
    ui_play_sound(6);
    sound_stop_by_index(0x1E, 0);
    hud_moby_delete_all();
}
