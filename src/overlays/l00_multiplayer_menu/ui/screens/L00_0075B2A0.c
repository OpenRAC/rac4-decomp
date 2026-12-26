#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[8];
    s32 connection;
    u8 padC[0x258 - 0xC];
    s32 f258;
    u8 pad25C[0x644 - 0x25C];
    s32 pending_clients[10];
    s32 pending_values[10];
    u8 pad694[0x7F8 - 0x694];
    u8 f7F8;
} OnlineSessionState;

typedef struct {
    u8 pad0[0x104];
    u8 client_indices[10];
    u8 ready_states[10];
    u8 pad118[0x1A6 - 0x118];
    u8 player_count;
} MatchSetup;

extern void dme_send_app(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, void *t1);
extern OnlineSessionState online_session_state_short[];
extern s32 mp_room_slot_message_type;
extern MatchSetup *match_setup;

/* Clears the pending entries of a ten-entry table, then flags arg0 when the count of players in state 6 equals a total. */
void func_L00_0075B2A0(u8 *arg0) {
    u8 buf[0x18];
    s32 i;
    s32 count;

    count = 1;
    for (i = 1; i < 10; i++) {
        if (online_session_state_short[0].pending_clients[i] != -1) {
            *(s32 *)buf = i;
            buf[5] = 0;
            buf[4] = 0;
            buf[6] = online_session_state_short[0].pending_values[i];
            if (online_session_state_short[0].f258 == 0) {
                dme_send_app(online_session_state_short[0].f7F8 | 0x50, online_session_state_short[0].connection, online_session_state_short[0].pending_clients[i], mp_room_slot_message_type, 0x20, buf);
            }
            online_session_state_short[0].pending_clients[i] = -1;
        }
        if (match_setup->client_indices[i] != 0xFF && match_setup->ready_states[i] == 6) {
            count++;
        }
    }
    arg0[0x260] = count == match_setup->player_count;
}
