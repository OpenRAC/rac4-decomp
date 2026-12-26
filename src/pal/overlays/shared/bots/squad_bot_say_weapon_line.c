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

/* Sometimes has the bot say a line about weapon `weapon` (2, 5, 6 or 7), with a voice of its own
   for each of the two bots. At most once in 6000 frames, with a one in eight chance. */
void squad_bot_say_weapon_line(u8 *moby, s32 weapon) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *squad = squad_get_pal();
    s16 message;
    u8 bot_id;

    if (vars[0x688] != 0) {
        return;
    }
    if (moby[0x20] == 0x18 || moby[0x69] == 5) {
        return;
    }
    if (game_frame_count - *(s32 *)(squad + 0x38) < 6000) {
        return;
    }
    if (message_playback_state[0] == 1 || D_0024AE4C[0] > 0) {
        return;
    }
    if (rand_below_pal(8) != 0) {
        return;
    }
    bot_id = vars[0x679];
    message = -1;
    if (bot_id == 1) {
        switch (weapon) {
        case 5:
            message = random_choice_no_repeat(vars + 0x691, 2, 0x2A39, 0x2A3A);
            break;
        case 2:
            message = random_choice_no_repeat(vars + 0x691, 2, 0x2A3C, 0x2A3D);
            break;
        case 6:
            message = random_choice_no_repeat(vars + 0x691, 2, 0x2A41, 0x2A42);
            break;
        case 7:
            message = random_choice_no_repeat(vars + 0x691, 2, 0x2A44, 0x2A45);
            break;
        }
    } else if (bot_id == 2) {
        switch (weapon) {
        case 5:
            message = random_choice_no_repeat(vars + 0x691, 2, 0x335D, 0x2A3B);
            break;
        case 2:
            message = random_choice_no_repeat(vars + 0x691, 2, 0x2A3E, 0x2A3F, 0x2A40);
            break;
        case 6:
            message = random_choice_no_repeat(vars + 0x691, 2, 0x335E, 0x2A43);
            break;
        case 7:
            message = random_choice_no_repeat(vars + 0x691, 2, 0x335F, 0x2A46);
            break;
        }
    }
    if (message >= 0) {
        *(s32 *)(squad + 0x18) = game_frame_count;
        *(s32 *)(squad + 0x38) = game_frame_count;
        *(s32 *)(vars + 0x6D4) = message;
        message_request_pal(message, -1, 3, moby, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
