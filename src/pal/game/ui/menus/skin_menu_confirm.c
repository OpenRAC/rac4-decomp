#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 kind;
    s32 item;
    s32 cost;
    s32 fC;
    s32 f10;
    s32 label;
} Item;
extern u8 skin_menu_list[];
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 D_00322F38[];
extern s32 shop_item_is_unlocked(const Item *item);
extern void skin_menu_buy(s32 choice);
extern const char *text_get(s32 id);
extern void ui_message_box_open(s32 mode, const char *label,
                          void (*action)(s32), s32 buttons,
                          s32 f4, s32 f5, s32 f6, f32 timeout);
extern void ui_play_sound(s32 sound);

/* Acts on the highlighted skin entry: buys at once when free, asks for confirmation when it has
   a price, or plays the refusal sound. */
void skin_menu_confirm(void)
{
    u8 *list = skin_menu_list;
    u32 row;
    s32 selected;
    Item *item;
    s32 allowed;

    if (*(s32 *)(list + 0x50) != 0) {
        selected = *(s32 *)(list + 0x54);
        if (selected < 0) {
            row = 0;
        } else {
            row = *(u32 *)(list + 0x34) + (u32)selected * 24;
        }
        allowed = 1;
        item = *(Item **)(row + 8);
        if (is_online_game == 0 && D_0021EE58 == 1 && item->label == 0x30EB) {
            if (D_00322F38[0] == 0) {
                allowed = 0;
            }
        }
        if (allowed != 0) {
            if (shop_item_is_unlocked(item) != 0) {
                if (item->cost <= 0) {
                    skin_menu_buy(1);
                } else {
                    ui_message_box_open(4, text_get(0x8D0), skin_menu_buy,
                                  3, 0, 0, 0, -1.0f);
                }
            } else {
                ui_play_sound(4);
            }
        } else {
            ui_play_sound(4);
        }
    }
}
