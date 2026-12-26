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
extern s32 random_choice_no_repeat(void *, s32, ...);
extern void message_request_pal(s16, s16, s16, void *, f32, f32, f32, f32);

void squad_bot_say_revived_line(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    u8 *state = squad_get_pal();
    s16 id;
    u8 kind;

    if (vars[0x688] != 0) {
        return;
    }
    if (arg0[0x20] == 0x18 || arg0[0x69] == 5) {
        return;
    }
    if (game_frame_count - *(s32 *)(state + 0x44) < 6000) {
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
        id = random_choice_no_repeat(vars + 0x694, 2, 0x2A8B, 0x2A8C);
    } else if (kind == 2) {
        id = random_choice_no_repeat(vars + 0x694, 1, 0x2A90);
    }
    if (id >= 0) {
        *(s32 *)(state + 0x18) = game_frame_count;
        *(s32 *)(vars + 0x6D4) = id;
        *(s32 *)(state + 0x44) = game_frame_count;
        message_request_pal(id, -1, 3, arg0, 0.0f, 1.0f, 0.0f, 64.0f);
    }
}
