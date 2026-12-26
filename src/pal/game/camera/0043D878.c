#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 p0[0xD4];
    f32 approach_rate, return_rate;
    union {
        f32 value;
        s32 bits;
    } target;
    s32 hold_timer;
    u8 tail[0x38C];
} CameraBlendRates;
extern CameraBlendRates camera_states[];
extern f32 D_002212E0;
extern f32 func_00476080(f32 *, f32, f32);
extern s32 timer_tick_pal(s32 *);
/* Like `camera_update_scene_fade` for the value in D_002212E0, with a separate rate for the way back. */
void func_0043D878(s32 player)
{
    CameraBlendRates *state = (CameraBlendRates *)((u32)camera_states + (u32)player * 0x470);
    if (state->approach_rate != 0.0f) {
        if (state->target.value != 0.0f)
            func_00476080((f32 *)((u32)player * 4 + (u32)&D_002212E0), state->target.value, state->approach_rate);
        else
            func_00476080((f32 *)((u32)player * 4 + (u32)&D_002212E0), state->target.value, state->return_rate);
        if (*(f32 *)((u32)player * 4 + (u32)&D_002212E0) == state->target.value) {
            if (timer_tick_pal(&state->hold_timer) == 1)
                state->target.bits = 0;
        }
        if (state->target.value <= 0.0f && *(f32 *)((u32)player * 4 + (u32)&D_002212E0) <= 0.0f)
            state->approach_rate = 0.0f;
    }
}
