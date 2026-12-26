/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_context_current(void);
extern u8 hud_popups[];

/* Fades the second popup box by 0.04 and clears its flag at zero. */
void hud_popup_title_fade(void) {
    s32 offset;
    u8 *base;
    u8 *q;
    f32 *alpha;
    f32 clamped;

    offset = gui_context_current() * 0xEC;
    base = hud_popups;
    q = base + 0xD4;
    alpha = (f32 *)(q + offset);
    *alpha -= 0.04f;
    clamped = *alpha;
    clamped = clamped > 1.0f ? 1.0f : clamped;
    clamped = clamped < 0.0f ? 0.0f : clamped;
    gui_element_set_alpha(0xE0004, clamped);
    gui_element_set_alpha(0xE0005, clamped);
    gui_element_set_alpha(0xE0006, clamped);
    if (*alpha <= 0.0f) {
        *(s32 *)(base + offset) &= ~2;
    }
}
