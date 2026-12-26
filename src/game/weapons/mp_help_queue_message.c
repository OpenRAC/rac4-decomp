#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void mp_help_mark_shown(u8 *object, s32 bit);
extern u8 game_settings[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 game_frame_count;
extern const s32 mp_help_message_params[];
extern s32 message_state[];
extern s16 message_queue[];

/* Queue the message for this bit when idle, then mark the bit for the team. */
void mp_help_queue_message(u8 *object, s32 bit)
{
    if (is_online_game == 0 && D_0021EDD8 == 0) {
        return;
    }
    if (game_settings[5] == 0) {
        return;
    }
    if (object[0x266D] == 0) {
        return;
    }
    if (game_frame_count < 10) {
        return;
    }
    if (message_state[0] == 1) {
        return;
    }
    if (message_queue[2] > 0) {
        return;
    }
    message_state[5] = mp_help_message_params[bit * 2 + 1];
    message_state[2] = mp_help_message_params[bit * 2];
    mp_help_mark_shown(object, bit);
}
