/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 (*net_message_zero_game_handler)();

typedef struct {
    u8 pad0[0x218];
    s32 f218;
    u8 pad2[0x6A0 - 0x21C];
    s32 slot_stamp[10];
    u8 pad3[1];
    u8 client_slot[16];
} NetState;

extern NetState online_session_state;

/* Receive handler for network message type 0: notes the current value of the word at +0x218 as
   the sender's latest entry in a per-player table, then returns the result of the game's handler
   at `net_message_zero_game_handler`, or -1 if there is none. */
s32 net_on_message_0(s32 a0, s32 a1, s32 sender, s32 a3)
{
    u8 player_slot = online_session_state.client_slot[sender];
    s32 result;

    if (player_slot < 10) {
        online_session_state.slot_stamp[player_slot] = online_session_state.f218;
    }
    result = -1;
    if (net_message_zero_game_handler != 0) {
        result = net_message_zero_game_handler(a0, a1, sender, a3);
    }
    return result;
}
