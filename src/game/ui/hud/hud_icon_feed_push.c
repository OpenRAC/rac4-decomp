#include "ui_object.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 image_index;
    f32 timer;
} IconFeedSlot;

extern s32 gui_element_set_image_index(s32 handle, u32 value);
extern IconFeedSlot hud_icon_feed[];
extern IconFeedSlot hud_player_icon_feeds[][5];
extern s32 hud_popup_shared_short[];
/* Keep the retail gp-relative load. The strong definition is in game/004A3848.c. */
s32 D_0021F678 __attribute__((weak)) = 0;

// Push arg1 into the message history (row arg0 in multiplayer), resend each slot with `gui_element_set_image_index` and set a 6.0 timer.
void hud_icon_feed_push(s32 arg0, s32 arg1)
{
    s32 j;

    hud_popup_shared_short[9] |= 4;
    if (D_0021F678 >= 2) {
        if (D_0021F678 == 2) {
            if (arg0 == 1) {
                arg0 = 2;
            }
        }
        if (D_0021F678 == 3) {
            if (arg0 == 1) {
                arg0 = 2;
            } else if (arg0 == 2) {
                arg0 = 3;
            }
        }
        for (j = 2; j > 0; j--) {
            hud_player_icon_feeds[arg0][j].image_index = hud_player_icon_feeds[arg0][j - 1].image_index;
            hud_player_icon_feeds[arg0][j].timer = hud_player_icon_feeds[arg0][j - 1].timer;
            gui_element_set_image_index(arg0 * 3 + 0xE0003 + j, hud_player_icon_feeds[arg0][j].image_index);
        }
        gui_element_set_image_index(arg0 * 3 + 0xE0003, arg1);
        hud_player_icon_feeds[arg0][0].image_index = arg1;
        hud_player_icon_feeds[arg0][0].timer = 6.0f;
    } else {
        for (j = 4; j > 0; j--) {
            hud_icon_feed[j].image_index = hud_icon_feed[j - 1].image_index;
            hud_icon_feed[j].timer = hud_icon_feed[j - 1].timer;
            gui_element_set_image_index(j + 0xE0003, hud_icon_feed[j].image_index);
        }
        gui_element_set_image_index(0xE0003, arg1);
        hud_icon_feed[0].image_index = arg1;
        hud_icon_feed[0].timer = 6.0f;
    }
}
