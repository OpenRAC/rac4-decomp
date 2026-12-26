/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 state; char _p4[0x4C]; } Slot_50;
typedef struct { char _p0[0x184]; Slot_50 *peers; char _p188[0x14]; u16 peer_capacity; } Conn_19e;
extern s32 net_session_broadcast_peer_removed(Conn_19e *, u16);
/* Broadcasts the removal of peer lost_index only when no connected peer lies between lost_index and peer a,
   counting backwards with wrap-around, so probably only one peer announces it. */
s32 net_session_broadcast_removal_if_next(Conn_19e *session, u16 local_index, u16 lost_index) {
    s32 found = 0;
    u16 index = 0;
    if (local_index != 0) {
        if (lost_index < local_index) {
            index = local_index - 1;
        }
    } else {
        index = session->peer_capacity - 1;
    }
    while (lost_index < index) {
        if (session->peers[index].state == 3) {
            found = 1;
        }
        if (session->peers[index].state == 4) {
            found = 1;
        }
        index--;
    }
    if (!found) {
        net_session_broadcast_peer_removed(session, lost_index);
    }
    return 0;
}
