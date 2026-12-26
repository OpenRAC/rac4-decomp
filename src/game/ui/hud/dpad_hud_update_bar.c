#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
/* The float parameters of `gui_element_set_fill_fraction` come before its third int parameter, which sets retail's argument load order. */

typedef struct DpadHudState {
    u8 pad0[0x58];
    s32 unk58;
    f32 shown_fraction;
    u8 pad60[4];
} DpadHudState;

extern DpadHudState dpad_hud_states[];
extern u8 *hero_list[];
extern s32 dpad_hud_widgets;
extern s32 gui_context_current(void);
extern u8 *local_hero_get(s32);
extern s32 ui_id_offset(void *, s32);
extern s32 gui_element_set_fill_fraction(s32, s32, f32, f32, s32);

/* When the current player's value at hero offset 0x2FBC changes, redraws the panel's fill bar
   (elements 5 and 6) with it. */
void dpad_hud_update_bar(void) {
    s32 player = gui_context_current();
    DpadHudState *state = &dpad_hud_states[player];
    u8 *player_data = local_hero_get(player);
    f32 fraction = *(f32 *)(hero_list[player_data[0x2FEA]] + 0x2FBC);

    if (fraction != state->shown_fraction) {
        s32 bar_background;
        state->shown_fraction = fraction;
        bar_background = ui_id_offset(&dpad_hud_widgets, 5);
        gui_element_set_fill_fraction(bar_background, ui_id_offset(&dpad_hud_widgets, 6), state->shown_fraction, 0.0f, state->unk58);
    }
}
