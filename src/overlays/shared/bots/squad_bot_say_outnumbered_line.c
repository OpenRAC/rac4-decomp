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
extern s32 func_L00_005E60D0(s32, s32);
extern s32 random_choice_no_repeat(u8 *a0, s32 n, ...);

/* Picks a slot for the object at arg0 when its state byte matches and the timers allow it. */
void squad_bot_say_outnumbered_line(u8 *arg0)
{
    u8 *state;
    u8 *rec;
    s32 pick;

    state = *(u8 **)(arg0 + 0xAC);
    rec = func_L00_005F2FB8();
    if (state[0x679] == *(s32 *)(rec + 0x30) && state[0x688] == 0 &&
        arg0[0x20] != 0x18 && arg0[0x69] != 5 &&
        game_frame_count - *(s32 *)(rec + 0x58) >= 0x1C20 && message_playback_state_short[0] != 1 &&
        D_24AD4C[0] <= 0 && func_L00_005E60A0(8) == 0) {
        pick = -1;
        if (state[0x679] == 1) {
            pick = (s16)random_choice_no_repeat(state + 0x699, 9, 0x2A1C, 0x2A1D, 0x2A1E,
                                          0x2A1F, 0x2A20, 0x2A21, 0x2A22, 0x2A23, 0x2A24);
        } else if (state[0x679] == 2) {
            pick = (s16)random_choice_no_repeat(state + 0x699, 13, 0x3357, 0x3358, 0x3359,
                                          0x335A, 0x335B, 0x335C, 0x2A25, 0x2A26,
                                          0x2A27, 0x2A28, 0x2A29, 0x2A2A, 0x2A2B);
        }
        if (pick >= 0) {
            *(s32 *)(rec + 0x18) = game_frame_count;
            *(s32 *)(state + 0x6D4) = pick;
            *(s32 *)(rec + 0x58) = game_frame_count;
            *(s32 *)(rec + 0x30) = func_L00_005E60D0(1, 2);
            func_L00_005C9638(pick, -1, 3, arg0, 1.0f, 1.0f, 0.0f, 64.0f);
        }
    }
}
