/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_player_remove_flags(s32 arg0, s32 arg1);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_context_current(void);
extern u8 hud_popups[];

/* Fades the message popup by 0.04, and at zero clears its flag and releases the player's lock
   0x40. */
void hud_popup_message_fade(void) {
    s32 player;
    s32 offset;
    u8 *base;
    u8 *q;
    f32 *alpha;
    f32 clamped;

    player = gui_context_current();
    offset = player * 0xEC;
    base = hud_popups;
    q = base + 0xD0;
    alpha = (f32 *)(q + offset);
    *alpha -= 0.04f;
    clamped = *alpha;
    clamped = clamped > 1.0f ? 1.0f : clamped;
    clamped = clamped < 0.0f ? 0.0f : clamped;
    gui_element_set_alpha(0xE0001, clamped);
    gui_element_set_alpha(0xE0002, clamped);
    gui_element_set_alpha(0xE0003, clamped);
    if (*alpha <= 0.0f) {
        *(s32 *)(base + offset) &= ~1;
        ui_player_remove_flags(player, 0x40);
    }
}
