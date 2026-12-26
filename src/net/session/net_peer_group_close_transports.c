/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0; s32 first_connection; s32 second_connection; } NetExtraSlot;
typedef struct { s32 f0; s32 first_connection; s32 second_connection; char pad[0x44]; } NetPeerSlot;
extern void net_groups_leave_all();
extern void net_session_clear_peer(void *arg0, void *arg1);
extern void net_conn_disconnect();

/* Closes the transports of every active peer and of the 32 extra slots, then resets the group's
   index fields. */
void net_peer_group_close_transports(u8 *group) {
    NetPeerSlot *peer;
    NetExtraSlot *tab;
    NetExtraSlot *t;
    u16 i;

    if (group == NULL) {
        return;
    }
    i = 0;
    net_groups_leave_all();
    peer = *(NetPeerSlot **)(group + 0x184);
    if (*(u16 *)(group + 0x19C) != 0) {
        do {
            if (peer->f0 != 0) {
                if (peer->first_connection != 0) {
                    net_conn_disconnect(*(s32 *)group, peer->first_connection);
                }
                if (peer->second_connection != 0) {
                    net_conn_disconnect(*(s32 *)group, peer->second_connection);
                }
                net_session_clear_peer(group, peer);
                peer->first_connection = 0;
                peer->second_connection = 0;
            }
            i = i + 1;
            peer++;
        } while (i < *(u16 *)(group + 0x19C));
    }
    i = 0;
    tab = (NetExtraSlot *)(group + 4);
    do {
        t = tab + i;
        if (t->f0 != 0) {
            net_conn_disconnect(*(s32 *)group, t->f0);
            t->f0 = 0;
        }
        i = i + 1;
    } while (i < 0x20);
    *(s16 *)(group + 0x1A0) = 0;
    *(s16 *)(group + 0x1A2) = -2;
    *(s16 *)(group + 0x1A4) = -2;
    *(s16 *)(group + 0x1E0) = 1;
}
