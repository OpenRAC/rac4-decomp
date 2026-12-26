#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern u8 ui_full_screen_message_box_short[];
extern u8 ui_player_message_boxes_short[];

/* Sets the enable flag of entry arg0 and, when its amount is nonzero, sends the amount to its channels. */
void ui_message_box_apply_fade(s32 arg0) {
    u8 *p;
    s32 base;
    s32 i;

    if (arg0 == 4) {
        p = ui_full_screen_message_box_short;
    } else {
        p = ui_player_message_boxes_short + (arg0 << 9);
    }
    base = arg0 << 6;
    gui_element_set_visible(base + 0x130002, *p);
    if (*(f32 *)(p + 4) != 0.0f) {
        gui_element_set_alpha(base + 0x130004, *(f32 *)(p + 4));
        for (i = 0; i < *(s32 *)(p + 0x10); i++) {
            gui_element_set_alpha(base + 0x130006 + i * 2, *(f32 *)(p + 4));
            gui_element_set_alpha(base + 0x130005 + i * 2, *(f32 *)(p + 4));
        }
    }
}
