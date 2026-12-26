#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 unk0;
    f32 timer;
} Type1;

typedef struct {
    f32 timer;
    s32 unk4;
} Type2;

extern u8 quick_select_is_list_open(s32 arg0);
extern void gui_element_set_visible(s32, s32);
extern Type1 hud_icon_feed[];
extern Type2 hud_player_icon_feed_timers[][5];
extern s32 hud_popup_shared[];

s32 D_0021F678 = 0;

/* Counts down the flashing indicator widgets, five in one row or three per player with two or
   more players, and clears a flag once none is active. */
void hud_flash_timers_update(void) {
    s32 active = 0;
    s32 i;
    s32 j;

    if (D_0021F678 >= 2) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                Type2 *flash = &hud_player_icon_feed_timers[i][j];
                if (flash->timer > 0.0f) {
                    active = 1;
                    gui_element_set_visible(i * 3 + 0xE0003 + j, quick_select_is_list_open(i) ^ 1);
                    flash->timer -= 0.016666668f;
                } else {
                    gui_element_set_visible(i * 3 + 0xE0003 + j, 0);
                }
            }
        }
    } else {
        s32 k;
        for (k = 0; k < 5; k++) {
            if (hud_icon_feed[k].timer > 0.0f) {
                active = 1;
                gui_element_set_visible(k + 0xE0003, quick_select_is_list_open(k) ^ 1);
                hud_icon_feed[k].timer -= 0.016666668f;
            } else {
                gui_element_set_visible(k + 0xE0003, 0);
            }
        }
    }
    if (active == 0) {
        hud_popup_shared[9] &= ~4;
    }
}
