/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 (*net_message_9_game_handler)();

typedef struct {
    u8 pad0[0x218];
    s32 f218;
    u8 pad2[0x6A0 - 0x21C];
    s32 slot_stamp[10];
    u8 pad3[1];
    u8 client_slot[0x7CC - 0x6C9];
    s32 f7CC[10];
    s32 f7F4;
} NetState;

extern NetState online_session_state;

/* Receive handler for network message type 9: notes the current value of the word at +0x218 as
   the sender's latest entry in a per-player table, then returns the result of the game's handler
   at `net_message_9_game_handler`, or -1 if there is none. It also records the same value in the second per-player
   table and in the word at +0x7F4. */
s32 net_on_message_9(s32 a0, s32 a1, s32 sender, s32 a3)
{
    u8 player_slot = online_session_state.client_slot[sender];
    s32 result;

    if (player_slot < 10) {
        online_session_state.slot_stamp[player_slot] = online_session_state.f218;
        online_session_state.f7CC[player_slot] = online_session_state.f218;
        online_session_state.f7F4 = online_session_state.f218;
    }
    result = -1;
    if (net_message_9_game_handler != 0) {
        result = net_message_9_game_handler(a0, a1, sender, a3);
    }
    return result;
}
