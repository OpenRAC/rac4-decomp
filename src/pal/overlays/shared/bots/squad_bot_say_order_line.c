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

/* Has the bot answer an order of kind `order_kind` with one of its voice lines; half of the time
   it is a general one. Kind 1 is limited to once in 500 frames and then has a one in four
   chance, others to once in 50 frames. */
void squad_bot_say_order_line(u8 *moby, s32 order_kind) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *squad = squad_get_pal();
    s16 message;

    if (vars[0x688] != 0) {
        return;
    }
    if (moby[0x20] == 0x18 || moby[0x69] == 5) {
        return;
    }
    if (message_playback_state[0] == 1 || D_0024AE4C[0] > 0) {
        return;
    }
    if (order_kind == 1) {
        if (game_frame_count - *(s32 *)(squad + 0x5C) < 500) {
            return;
        }
        *(s32 *)(squad + 0x5C) = game_frame_count;
        if (rand_below_pal(4) != 0) {
            return;
        }
    } else if (game_frame_count - *(s32 *)(squad + 0x5C) < 50) {
        return;
    }
    message = -1;
    if (rand_below_pal(2) != 0) {
        if (vars[0x679] == 1) {
            message = random_choice_no_repeat(vars + 0x690, 12, 0x29D2, 0x29D3, 0x29D4, 0x29D5, 0x29D6, 0x29DB,
                                   0x29E2, 0x29E3, 0x29E4, 0x29E5, 0x29E6, 0x29E8);
        } else if (vars[0x679] == 2) {
            message = random_choice_no_repeat(vars + 0x690, 11, 0x29BB, 0x29BC, 0x29BF, 0x29C0, 0x29C3, 0x29C4,
                                   0x29C5, 0x29C7, 0x29C9, 0x29CD, 0x29CF);
        }
    } else {
        switch (order_kind) {
        case 2:
            if (vars[0x679] == 1) {
                message = random_choice_no_repeat(vars + 0x690, 5, 0x29EB, 0x29E8, 0x29E5, 0x29D2, 0x29DD);
            } else if (vars[0x679] == 2) {
                message = random_choice_no_repeat(vars + 0x690, 5, 0x29EA, 0x29BB, 0x29BC, 0x29BD, 0x29CF);
            }
            break;
        case 4:
            if (vars[0x679] == 1) {
                message = random_choice_no_repeat(vars + 0x690, 6, 0x29F2, 0x29F3, 0x29F5, 0x29F4, 0x29F6, 0x2AB1);
            } else if (vars[0x679] == 2) {
                message = random_choice_no_repeat(vars + 0x690, 9, 0x29F7, 0x29F8, 0x3353, 0x3354, 0x3355, 0x29BF,
                                       0x29C0, 0x29C3, 0x29E2);
            }
            break;
        case 10:
            if (vars[0x679] == 1) {
                message = random_choice_no_repeat(vars + 0x690, 5, 0x29F9, 0x29FA, 0x29E6, 0x29DB, 0x29D4);
            } else if (vars[0x679] == 2) {
                message = random_choice_no_repeat(vars + 0x690, 5, 0x29FB, 0x29FC, 0x29FD, 0x29BE, 0x29C5);
            }
            break;
        case 5:
            if (vars[0x679] == 1) {
                message = random_choice_no_repeat(vars + 0x690, 7, 0x29FE, 0x29FF, 0x2A00, 0x29D5, 0x29D3, 0x29E3,
                                       0x29E4);
            } else if (vars[0x679] == 2) {
                message = random_choice_no_repeat(vars + 0x690, 8, 0x3356, 0x2A01, 0x2A02, 0x29CD, 0x29C4, 0x29CC,
                                       0x29C9, 0x29C7);
            }
            break;
        case 1:
            if (vars[0x679] == 1) {
                message = random_choice_no_repeat(vars + 0x690, 8, 0x2A03, 0x2A04, 0x2A05, 0x2A06, 0x2A07, 0x2A08,
                                       0x29E0, 0x29E9);
            } else if (vars[0x679] == 2) {
                message = random_choice_no_repeat(vars + 0x690, 8, 0x2A0E, 0x2A09, 0x2A0D, 0x2A0A, 0x2A0B, 0x2A0C,
                                       0x29CD, 0x29BF);
            }
            break;
        case 6:
            if (vars[0x679] == 1) {
                message = random_choice_no_repeat(vars + 0x690, 4, 0x2A0F, 0x2A10, 0x29D6, 0x29D7);
            } else if (vars[0x679] == 2) {
                message = random_choice_no_repeat(vars + 0x690, 4, 0x2A11, 0x2A12, 0x2A13, 0x29C3);
            }
            break;
        case 12:
            if (vars[0x679] == 1) {
                message = random_choice_no_repeat(vars + 0x690, 3, 0x29E7, 0x29DE, 0x29DF);
            } else if (vars[0x679] == 2) {
                message = random_choice_no_repeat(vars + 0x690, 3, 0x2A15, 0x2A16, 0x29C8);
            }
            break;
        case 11:
            if (vars[0x679] == 1) {
                message = random_choice_no_repeat(vars + 0x690, 4, 0x29D4, 0x29D9, 0x29E2, 0x29E0);
            } else if (vars[0x679] == 2) {
                message = random_choice_no_repeat(vars + 0x690, 4, 0x29CC, 0x29C3, 0x29BC, 0x29BB);
            }
            break;
        case 3:
            if (vars[0x679] == 1) {
                message = random_choice_no_repeat(vars + 0x690, 2, 0x2A89, 0x2A8A);
            } else if (vars[0x679] == 2) {
                message = random_choice_no_repeat(vars + 0x690, 1, 0x2A8D);
            }
            break;
        }
    }
    if (message >= 0) {
        *(s32 *)(squad + 0x18) = game_frame_count;
        *(s32 *)(vars + 0x6D4) = message;
        *(s32 *)(squad + 0x5C) = game_frame_count;
        message_request_pal(message, -1, 3, moby, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
