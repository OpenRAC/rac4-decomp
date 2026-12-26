#include "common.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 f0; u8 f4; u8 f5; u8 f6; u8 pad[25]; } Args;
typedef struct { u8 pad0[8]; s32 connection; u8 pad1[0x248]; s32 f254; s32 f258; u8 pad2[0x59C]; u8 f7F8; } OnlineSessionState;
extern OnlineSessionState online_session_state[];
extern s32 mp_room_slot_message_type;
extern void dme_send_app(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, void *t1);

/* Store a value in the object and, if idle, send a request. */
void mp_lobby_menu_send_slot_request(u8 *obj, s32 a1, s32 a2) {
    Args buf;
    *(s32 *)(obj + 0x26C) = a1;
    buf.f6 = 1;
    buf.f0 = a2;
    buf.f5 = 0;
    buf.f4 = 0;
    if (online_session_state->f258 == 0) {
        dme_send_app(online_session_state->f7F8 | 0x50, online_session_state->connection, online_session_state->f254, mp_room_slot_message_type, 0x20, &buf);
    }
}
