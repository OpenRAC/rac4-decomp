#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern s32 message_playback_state[];
extern s16 D_0024AE4C[];
extern u8 *squad_get_pal(void);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern s32 random_choice_no_repeat(void *, s32, ...);
extern void message_request_pal(s16, s16, s16, void *, f32, f32, f32, f32);

void squad_bot_say_attacker_count_line(u8 *arg0, s32 arg1) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    u8 *state = squad_get_pal();
    s16 id;

    if (vars[0x688] != 0) {
        return;
    }
    if (arg0[0x20] == 0x18 || arg0[0x69] == 5) {
        return;
    }
    if (vars[0x679] != *(s32 *)(state + 0x30)) {
        return;
    }
    if (vars[0x67F] < arg1) {
        vars[0x67F] = arg1;
    } else {
        if (arg1 == 0) {
            vars[0x67F] = 0;
        }
        return;
    }
    if (game_frame_count - *(s32 *)(state + 0x48) < 6000) {
        return;
    }
    if (message_playback_state[0] == 1 || D_0024AE4C[0] > 0) {
        return;
    }
    if (rand_below_pal(8) != 0) {
        return;
    }
    id = -1;
    if (vars[0x679] == 1) {
        id = random_choice_no_repeat(vars + 0x695, 7, 0x2A2C, 0x2A2D, 0x2A2E, 0x2A2F, 0x2A33, 0x2A34, 0x2A35);
    } else if (vars[0x679] == 2) {
        id = random_choice_no_repeat(vars + 0x695, 10, 0x3361, 0x3362, 0x3363, 0x3364, 0x3365, 0x34EC,
                               0x2A5F, 0x2A60, 0x2A61, 0x2A62);
    }
    if (id >= 0) {
        *(s32 *)(state + 0x18) = game_frame_count;
        *(s32 *)(vars + 0x6D4) = id;
        *(s32 *)(state + 0x48) = game_frame_count;
        *(s32 *)(state + 0x30) = rand_int_pal(1, 2);
        message_request_pal(id, -1, 3, arg0, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
