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

void squad_bot_say_outnumbered_line(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    u8 *state = squad_get_pal();
    s16 id;
    u8 kind;

    if (vars[0x679] != *(s32 *)(state + 0x30)) {
        return;
    }
    if (vars[0x688] != 0) {
        return;
    }
    if (arg0[0x20] == 0x18 || arg0[0x69] == 5) {
        return;
    }
    if (game_frame_count - *(s32 *)(state + 0x58) < 6000) {
        return;
    }
    if (message_playback_state[0] == 1 || D_0024AE4C[0] > 0) {
        return;
    }
    if (rand_below_pal(8) != 0) {
        return;
    }
    kind = vars[0x679];
    id = -1;
    if (kind == 1) {
        id = random_choice_no_repeat(vars + 0x699, 9, 0x2A1C, 0x2A1D, 0x2A1E, 0x2A1F, 0x2A20, 0x2A21,
                               0x2A22, 0x2A23, 0x2A24);
    } else if (kind == 2) {
        id = random_choice_no_repeat(vars + 0x699, 13, 0x3357, 0x3358, 0x3359, 0x335A, 0x335B, 0x335C,
                               0x2A25, 0x2A26, 0x2A27, 0x2A28, 0x2A29, 0x2A2A, 0x2A2B);
    }
    if (id >= 0) {
        *(s32 *)(state + 0x18) = game_frame_count;
        *(s32 *)(vars + 0x6D4) = id;
        *(s32 *)(state + 0x58) = game_frame_count;
        *(s32 *)(state + 0x30) = rand_int_pal(1, 2);
        message_request_pal(id, -1, 3, arg0, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
