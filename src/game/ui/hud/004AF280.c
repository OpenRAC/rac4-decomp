#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
/* The float parameters of `gui_element_set_fill_fraction` come before its third int parameter, which sets retail's argument load order. */

typedef struct S4AF280_A {
    u8 pad0[0x58];
    s32 unk58;
    f32 unk5C;
    u8 pad60[4];
} S4AF280_A;

extern S4AF280_A dpad_hud_states[];
extern u8 *hero_list[];
extern s32 D_002216B0;
extern s32 gui_context_current(void);
extern u8 *local_hero_get(s32);
extern s32 ui_id_offset(void *, s32);
extern s32 gui_element_set_fill_fraction(s32, s32, f32, f32, s32);

/* When the current player's value at hero offset 0x2FBC changes, redraws the panel's fill bar
   (elements 5 and 6) with it. */
void func_004AF280(void) {
    s32 player = gui_context_current();
    S4AF280_A *state = &dpad_hud_states[player];
    u8 *player_data = local_hero_get(player);
    f32 fraction = *(f32 *)(hero_list[player_data[0x2FEA]] + 0x2FBC);

    if (fraction != state->unk5C) {
        s32 bar_background;
        state->unk5C = fraction;
        bar_background = ui_id_offset(&D_002216B0, 5);
        gui_element_set_fill_fraction(bar_background, ui_id_offset(&D_002216B0, 6), state->unk5C, 0.0f, state->unk58);
    }
}
