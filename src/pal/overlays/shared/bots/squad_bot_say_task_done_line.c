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

/* When `kind` is 5, sometimes has the bot say a line. At most once in 3000 frames, with a one in
   four chance. */
void squad_bot_say_task_done_line(u8 *moby, s32 kind) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *squad = squad_get_pal();
    s16 message;

    if (vars[0x688] != 0) {
        return;
    }
    if (moby[0x20] == 0x18 || moby[0x69] == 5) {
        return;
    }
    if (game_frame_count - *(s32 *)(squad + 0x4C) < 3000) {
        return;
    }
    if (message_playback_state[0] == 1 || D_0024AE4C[0] > 0) {
        return;
    }
    if (rand_below_pal(4) != 0) {
        return;
    }
    message = -1;
    switch (kind) {
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        if (vars[0x679] == 1) {
            message = random_choice_no_repeat(vars + 0x696, 2, 0x2A91, 0x2A92);
        } else if (vars[0x679] == 2) {
            message = random_choice_no_repeat(vars + 0x696, 1, 0x2A93);
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    }
    if (message >= 0) {
        *(s32 *)(squad + 0x18) = game_frame_count;
        *(s32 *)(vars + 0x6D4) = message;
        *(s32 *)(squad + 0x4C) = game_frame_count;
        message_request_pal(message, -1, 3, moby, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
