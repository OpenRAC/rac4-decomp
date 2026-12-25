/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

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
extern s32 D_00221728;
extern s32 D_00221730;
extern s32 gui_context_current(void);
extern u32 func_00499650(s32 row, s32 column);
extern s32 func_00498670(f32 *a, s32 b, s32 c, f32 x);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 func_005063C0(s32 handle, u32 value);
extern u32 func_004989C0(s32 a0, s32 a1);
extern s32 func_00454480(s32 color, s32 target, f32 blend);
extern f32 math_unlerp_clamped(f32 value, f32 lower, f32 upper);
extern f32 lerp_float(f32 a, f32 b, f32 t);
extern f32 ui_pulse_wave(f32 value, f32 scale, f32 low, f32 high);
extern s32 func_00506760(u32 id, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* Sets the colours of this context's bar items, pulsing them while the ratio is below 0.6. */
void func_004A6C78(void)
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
                bottom = func_00499650(0, 1);
            } else {
                bottom = func_00499650(1, 1);
            }
            top = func_00498670(&state->f1C, 0x40000000, (bottom & 0xFFFFFF) | 0x40000000, 0.01f);
        }
        func_005063C0(ui_id_offset(&D_00221728, 1), top);
        ratio = state->fC / state->f14;
        top = func_004989C0(ctx, 1);
        bottom = func_00454480(func_004989C0(ctx, 0), 0x80000000, 0.25f);
        if (ratio < 0.6f) {
            spread = math_unlerp_clamped(ratio, 0.0f, 0.6f);
            state->f48 += lerp_float(0.01f, 0.2f, 1.0f - spread);
            shaped = ui_pulse_wave(state->f48, 0.5f, 0.2f, 0.3f);
            span = math_unlerp_clamped(ratio, 0.6f, 0.0f);
            bottom = func_00454480(bottom, func_00454480(bottom, top, span), shaped);
            top = func_00454480(top, func_00454480(top, 0x80FFFFFF, span), shaped);
        }
        func_00506760(ui_id_offset(&D_00221728, 8), top, bottom, top, bottom);
    } else {
        ratio = state->f0 / state->f8;
        top = func_00499650(4, 0);
        bottom = func_00499650(4, 2);
        if (ratio < 0.6f) {
            spread = math_unlerp_clamped(ratio, 0.0f, 0.6f);
            state->f48 += lerp_float(0.01f, 0.2f, 1.0f - spread);
            shaped = ui_pulse_wave(state->f48, 0.5f, 0.2f, 0.3f);
            span = math_unlerp_clamped(ratio, 0.6f, 0.0f);
            top = func_00454480(top, func_00454480(top, 0x80FFFFFF, span), shaped);
        }
        func_00506760(ui_id_offset(&D_00221730, 8), top, bottom, top, bottom);
    }
}
