#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void online_session_create(void);
extern s32 net_get_host_index_locked(s32 arg0, s32 arg1);

struct OnlineSessionState {
    u8 pad0[0x8];
    s32 connection;
    u8 padC[0x4];
    s32 local_client_id;
    u8 pad14[0x218 - 0x14];
    s32 server_time;
    u8 pad21C[0x4];
    s32 f220;
    u8 pad224[0x250 - 0x224];
    u8 is_host;
    u8 pad251[0x3];
    s32 host_client_id;
    s32 local_match;
};
extern struct OnlineSessionState online_session_state;
extern s32 D_002120F4[];
extern void (*net_host_role_callback[1])(void);

/* Syncs the state block's counter at 0x254 with 0x10, then runs the optional callback. */
void net_setup_host_role(void) {
    struct OnlineSessionState *p = &online_session_state;
    s32 count = p->local_client_id;

    D_002120F4[0] = count;
    if (p->local_match == 1) {
        p->is_host = 1;
        p->host_client_id = count;
        online_session_create();
    } else {
        p->is_host = 0;
        net_get_host_index_locked((s32)&p->host_client_id, p->connection);
        if (p->local_client_id == p->host_client_id) {
            p->is_host = 1;
            online_session_create();
        }
    }
    online_session_state.f220 = online_session_state.server_time;
    if (net_host_role_callback[0] != 0) {
        net_host_role_callback[0]();
    }
}
