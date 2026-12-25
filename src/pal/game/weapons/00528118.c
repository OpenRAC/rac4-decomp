#include "common.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern void func_00528078(u8 *object, s32 bit);
extern u8 D_00171DB8[];
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 game_frame_count;
extern const s32 D_003D3E88[];
extern s32 message_state[];
extern s16 message_queue[];

/* Queue the message for this bit when idle, then mark the bit for the team. */
void func_00528118(u8 *object, s32 bit)
{
    if (is_online_game == 0 && D_0021EE58 == 0) {
        return;
    }
    if (D_00171DB8[5] == 0) {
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
    message_state[5] = D_003D3E88[bit * 2 + 1];
    message_state[2] = D_003D3E88[bit * 2];
    func_00528078(object, bit);
}
