#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 prefix[0xC8];
    f32 fade_speed, fade_target;
    s32 hold_timer;
    u8 tail[0x39C];
} CameraSceneFade;
extern CameraSceneFade camera_states[];
extern f32 D_002212D0;
extern f32 func_00476080(f32 *, f32, f32);
extern s32 timer_tick_pal(s32 *);
/* Eases the value in D_002212D0 for a player toward its target, holds it for a number of frames,
   then returns it to zero and ends the effect. */
void camera_update_scene_fade(s32 player)
{
    CameraSceneFade *state = (CameraSceneFade *)((u32)camera_states + (u32)player * 0x470);
    if (state->fade_speed != 0.0f) {
        f32 *value = (f32 *)((u32)player * 4 + (u32)&D_002212D0);
        func_00476080(value, state->fade_target, state->fade_speed);
        if (*value == state->fade_target) {
            if (timer_tick_pal(&state->hold_timer) == 1)
                state->fade_target = 0.0f;
        }
        if (state->fade_target <= 0.0f && *(f32 *)((u32)player * 4 + (u32)&D_002212D0) <= 0.0f)
            state->fade_speed = 0.0f;
    }
}
