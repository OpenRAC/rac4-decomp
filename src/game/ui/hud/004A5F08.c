/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 f0;
    u8 unknown4[4];
    f32 f8;
    f32 fC;
    u8 unknown10[4];
    f32 f14;
    s32 f18;
    f32 f1C;
    u8 unknown20[8];
    u8 f28;
    u8 unknown29[0x1F];
    f32 f48;
    u8 unknown4C[4];
} State;

extern State hud_health[];
extern s32 D_00221628;
extern s32 D_00221630;
extern s32 gui_context_current(void);
extern u32 func_00498918(s32 row, s32 column);
extern s32 func_00498670(f32 *a, s32 b, s32 c, f32 x);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern u32 func_004989C0(s32 a0, s32 a1);
extern s32 color_mix(s32 color, s32 target, f32 blend);
extern f32 math_unlerp_clamped(f32 value, f32 lower, f32 upper);
extern f32 lerp_float(f32 a, f32 b, f32 t);
extern f32 ui_pulse_wave(f32 value, f32 scale, f32 low, f32 high);
extern s32 gui_element_set_corner_colors(u32 id, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* Sets the colours of this context's bar items, pulsing them while the ratio is below 0.6. */
void func_004A5F08(void)
{
    s32 ctx;
    State *state;
    s32 top;
    s32 bottom;
    f32 ratio;
    f32 spread;
    f32 shaped;
    f32 span;

    ctx = gui_context_current();
    state = &hud_health[ctx];
    if (!state->f28) {
        top = 0x40000000;
        if (state->f18) {
            if (state->f18 > 0) {
                bottom = func_00498918(0, 1);
            } else {
                bottom = func_00498918(1, 1);
            }
            top = func_00498670(&state->f1C, 0x40000000, (bottom & 0xFFFFFF) | 0x40000000, 0.01f);
        }
        gui_element_set_color(ui_id_offset(&D_00221628, 1), top);
        ratio = state->fC / state->f14;
        top = func_004989C0(ctx, 1);
        bottom = color_mix(func_004989C0(ctx, 0), 0x80000000, 0.25f);
        if (ratio < 0.6f) {
            spread = math_unlerp_clamped(ratio, 0.0f, 0.6f);
            state->f48 += lerp_float(0.01f, 0.2f, 1.0f - spread);
            shaped = ui_pulse_wave(state->f48, 0.5f, 0.2f, 0.3f);
            span = math_unlerp_clamped(ratio, 0.6f, 0.0f);
            bottom = color_mix(bottom, color_mix(bottom, top, span), shaped);
            top = color_mix(top, color_mix(top, 0x80FFFFFF, span), shaped);
        }
        gui_element_set_corner_colors(ui_id_offset(&D_00221628, 8), top, bottom, top, bottom);
    } else {
        ratio = state->f0 / state->f8;
        top = func_00498918(4, 0);
        bottom = func_00498918(4, 2);
        if (ratio < 0.6f) {
            spread = math_unlerp_clamped(ratio, 0.0f, 0.6f);
            state->f48 += lerp_float(0.01f, 0.2f, 1.0f - spread);
            shaped = ui_pulse_wave(state->f48, 0.5f, 0.2f, 0.3f);
            span = math_unlerp_clamped(ratio, 0.6f, 0.0f);
            top = color_mix(top, color_mix(top, 0x80FFFFFF, span), shaped);
        }
        gui_element_set_corner_colors(ui_id_offset(&D_00221630, 8), top, bottom, top, bottom);
    }
}
