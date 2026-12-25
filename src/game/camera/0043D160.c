#include "common.h"
#include "names/game.h"

typedef struct {
    u8 prefix[0xC8];
    f32 fC8, fCC;
    s32 fD0;
    u8 tail[0x39C];
} State;
extern State D_00229CE0[];
extern f32 D_002211D0;
extern f32 math_approach(f32 *, f32, f32);
extern s32 timer_tick(s32 *);
/* Eases the value in D_002211D0 for a player toward its target, holds it for a number of frames,
   then returns it to zero and ends the effect. */
void func_0043D160(s32 player)
{
    State *state = (State *)((u32)D_00229CE0 + (u32)player * 0x470);
    if (state->fC8 != 0.0f) {
        f32 *value = (f32 *)((u32)player * 4 + (u32)&D_002211D0);
        math_approach(value, state->fCC, state->fC8);
        if (*value == state->fCC) {
            if (timer_tick(&state->fD0) == 1)
                state->fCC = 0.0f;
        }
        if (state->fCC <= 0.0f && *(f32 *)((u32)player * 4 + (u32)&D_002211D0) <= 0.0f)
            state->fC8 = 0.0f;
    }
}
