#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void dme_send_app(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, void *t1);
extern void guber_event_free(void *entry);
extern s32 guber_event_get_send_size(u32 *arg0);
extern s32 guber_local_creator_id;
typedef struct {
    u8 pad0[8];
    s32 connection;
    u8 padC[0x218 - 0xC];
    s32 server_time;
    u8 pad21C[0x258 - 0x21C];
    s32 local_match;
    u8 pad25C[0x7F8 - 0x25C];
    u8 send_flags;
} OnlineSessionState;
typedef struct {
    u8 pad0[0x30];
    s32 guber_event_type;
} NetAppMessageTypes;
extern OnlineSessionState online_session_state_short;
extern NetAppMessageTypes net_app_message_types_short;
u8 *guber_event_active_list = 0;
u8 *guber_event_retired_list = 0;

// Flush pending entries of the +0x58 list, then release the deferred list.
void guber_events_flush(void) {
    u8 *p;
    s32 flags;

    for (p = guber_event_active_list; p != 0; p = *(u8 **)(p + 0x58)) {
        if (p[0x55] != 0 && *(s32 *)(p + 0x4C) <= online_session_state_short.server_time) {
            if (*(s32 *)(p + 0x50) != guber_local_creator_id && online_session_state_short.local_match == 0) {
                flags = online_session_state_short.send_flags | 0x40;
                dme_send_app(flags, online_session_state_short.connection, *(s32 *)(p + 0x50),
                              net_app_message_types_short.guber_event_type, guber_event_get_send_size((u32 *)p), p);
            }
            p[0x55] = 0;
        }
    }
    while (guber_event_retired_list != 0) {
        p = guber_event_retired_list;
        guber_event_retired_list = *(u8 **)(p + 0x58);
        guber_event_free(p);
    }
}
