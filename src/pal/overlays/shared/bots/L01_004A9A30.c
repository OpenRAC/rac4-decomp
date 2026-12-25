#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern s32 D_0023F380[];
extern s16 D_0024AE4C[];
extern void func_0045DFC8(s32, s32, s32, void *, f32, f32, f32, f32);
extern void *func_0047DE20(void);
extern s32 func_00472E40(s32);
extern s32 random_choice_no_repeat(u8 *a0, s32 n, ...);

/* Picks a random slot for the object at arg0 when its timers and globals allow it. */
void func_L01_004A9A30(u8 *arg0)
{
    u8 *state;
    u8 *rec;
    s32 pick;

    state = *(u8 **)(arg0 + 0xAC);
    rec = func_0047DE20();
    if (state[0x688] == 0 && arg0[0x20] != 0x18 && arg0[0x69] != 5 &&
        game_frame_count - *(s32 *)(rec + 0x54) >= 0xBB8 && D_0023F380[0] != 1 &&
        D_0024AE4C[0] <= 0 && func_00472E40(1) == 0) {
        pick = -1;
        if (state[0x679] == 1) {
            pick = (s16)random_choice_no_repeat(state + 0x698, 4, 0x2A79, 0x3368, 0x3369, 0x336A);
        } else if (state[0x679] == 2) {
            pick = (s16)random_choice_no_repeat(state + 0x698, 3, 0x2A7A, 0x2A8E, 0x2A86);
        }
        if (pick >= 0) {
            *(s32 *)(rec + 0x18) = game_frame_count;
            *(s32 *)(state + 0x6D4) = pick;
            *(s32 *)(rec + 0x54) = game_frame_count;
            func_0045DFC8(pick, -1, 3, arg0, 1.0f, 1.0f, 0.0f, 64.0f);
        }
    }
}
