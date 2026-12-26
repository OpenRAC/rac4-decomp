#include "pal/menu_state_00309940.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 meter_overlay_widgets;
extern f32 math_unlerp_clamped(f32 value, f32 lower, f32 upper);
extern f32 lerp_float_pal(f32 first, f32 last, f32 fraction);
extern f32 ui_pulse_wave(f32 value, f32 scale, f32 low, f32 high);
extern s32 color_mix_pal(s32 color, s32 target, f32 blend);
extern s32 ui_id_offset_pal(s32 *group, s32 id);
extern s32 gui_element_set_color(s32 handle, u32 value);

/* Blend item 5's colour while current is below 0.6, otherwise clear the accumulator. */
void meter_overlay_pulse_low_value(void) {
    PalMenuState00309940 *state;
    s32 color;
    f32 *slot;
    f32 spread;
    f32 step;
    f32 shaped;
    f32 span;

    state = &meter_overlay_state[0];
    color = state->f10;
    slot = &state->accumulator;
    if (state->current < 0.6f) {
        spread = math_unlerp_clamped(state->current, 0.0f, 0.6f);
        step = lerp_float_pal(0.01f, 0.2f, 1.0f - spread);
        *slot += step;
        shaped = ui_pulse_wave(*slot, 0.5f, 0.2f, 0.3f);
        span = math_unlerp_clamped(state->current, 0.6f, 0.0f);
        color = color_mix_pal(color, color_mix_pal(color, 0x80FFFFFF, span), shaped);
    } else {
        *slot = 0.0f;
    }
    gui_element_set_color(ui_id_offset_pal(&meter_overlay_widgets, 5), color);
}
