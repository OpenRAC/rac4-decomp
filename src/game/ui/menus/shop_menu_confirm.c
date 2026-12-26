#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 shop_item_is_unlocked(s32 *);
extern void ui_play_sound(s32);
extern void shop_menu_buy(s32);
extern const char *text_get(s32);
extern void ui_message_box_open(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern s32 shop_menu_list[];

/* Acts on the highlighted shop entry: buys at once when it costs nothing, opens a confirmation
   message box when it has a price, or plays the refusal sound. */
void shop_menu_confirm(void)
{
    s32 index;
    s32 *p;
    s32 *entry;
    const char *prompt;

    if (shop_menu_list[20] == 0) {
        return;
    }
    index = shop_menu_list[21];
    if (index < 0) {
        p = 0;
    } else {
        p = (s32 *)(shop_menu_list[13] + index * 24);
    }
    entry = (s32 *)p[2];
    if (shop_item_is_unlocked(entry) == 0) {
        goto fallback;
    }
    if (entry[2] <= 0) {
        shop_menu_buy(1);
        return;
    }
    prompt = text_get(0x8D0);
    ui_message_box_open(4, prompt, shop_menu_buy, 3, 0, 0, 0, -1.0f);
    return;

fallback:
    ui_play_sound(4);
}
