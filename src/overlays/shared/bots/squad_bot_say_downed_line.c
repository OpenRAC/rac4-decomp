#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern s32 message_playback_state_short[];
extern s16 D_24AD4C[];
extern void func_L00_005C9638(s32, s32, s32, void *, f32, f32, f32, f32);
extern void *func_L00_005F2FB8(void);
extern s32 func_L00_005E60A0(s32);
extern s32 random_choice_no_repeat(u8 *a0, s32 n, ...);

/* Picks a random slot for the object at arg0 when its timers and globals allow it. */
void squad_bot_say_downed_line(u8 *arg0)
{
    u8 *state;
    u8 *rec;
    s32 pick;

    state = *(u8 **)(arg0 + 0xAC);
    rec = func_L00_005F2FB8();
    if (state[0x688] == 0 && arg0[0x20] != 0x18 && arg0[0x69] != 5 &&
        game_frame_count - *(s32 *)(rec + 0x54) >= 0xE10 && message_playback_state_short[0] != 1 &&
        D_24AD4C[0] <= 0 && func_L00_005E60A0(1) == 0) {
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
            func_L00_005C9638(pick, -1, 3, arg0, 1.0f, 1.0f, 0.0f, 64.0f);
        }
    }
}
