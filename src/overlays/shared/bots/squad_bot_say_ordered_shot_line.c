#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern s32 message_playback_state[];
extern s16 D_0024AD4C[];
extern u8 *squad_get(void);
extern s32 rand_below(s32);
extern void message_request_once(s32, s32, s32);
extern void message_request(s16, s16, s16, void *, f32, f32, f32, f32);

/* Sometimes has the bot say a line about the target of its order of kind 4, chosen by the
   target's class. At most once in 7200 frames, with a one in four chance; a target of class
   0x2408 also requests a one-time message. */
void squad_bot_say_ordered_shot_line(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *squad = squad_get();
    s32 *order;
    u8 *target;
    s16 class_id;
    s16 message;
    u8 bot_id;

    if (vars[0x688] != 0) {
        return;
    }
    if (moby[0x20] == 0x18 || moby[0x69] == 5) {
        return;
    }
    order = *(s32 **)(vars + 0x6BC);
    if (order == 0) {
        return;
    }
    target = (u8 *)order[1];
    if (target == 0) {
        return;
    }
    if (order[0] != 4) {
        return;
    }
    if (*(s16 *)(target + 0xBC) == 0x2408 && message_playback_state[0] != 1 && D_0024AD4C[0] <= 0) {
        message_request_once(0x32F8, 0x743, 2);
    }
    if (game_frame_count - *(s32 *)(squad + 0x3C) < 7200) {
        return;
    }
    if (message_playback_state[0] == 1 || D_0024AD4C[0] > 0) {
        return;
    }
    if (rand_below(4) != 0) {
        return;
    }
    bot_id = vars[0x679];
    message = -1;
    if (bot_id == 1) {
        class_id = *(s16 *)(*(u8 **)(*(u8 **)(vars + 0x6BC) + 4) + 0xBC);
        if (class_id == 0x202A || class_id == 0x20BF || class_id == 0x2408) {
            message = 0x2A4E;
        } else if (class_id == 0x2722) {
            message = 0x2A4F;
        }
    } else if (bot_id == 2) {
        message = 0x2A4A;
    }
    if (message >= 0) {
        *(s32 *)(squad + 0x18) = game_frame_count;
        *(s32 *)(squad + 0x3C) = game_frame_count;
        *(s32 *)(vars + 0x6D4) = message;
        message_request(message, -1, 3, moby, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
