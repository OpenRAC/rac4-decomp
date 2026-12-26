/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef enum { ENT_STATE0 } EntState;
typedef struct { char _p0[0xC]; EntState fC; char _p10[0x10]; s32 f20; } Ent;
typedef struct { char _p0[0xC]; s32 fC; } Slot;
typedef struct { Slot *slots[0x100]; s32 f400; s32 f404; } Tbl;

extern void dme_send_peer_description(void *, s32);
extern s32 dme_get_client(s32 *table, u32 index);
extern void net_assign_peer_ranges(void *arg0, u32 arg1, s32 arg2, s32 arg3);

/* Message handler: stores a client's new state; when the local client is host, sends that client
   the object and record ranges it asks for. Returns the 4 bytes read, or -1. */
s32 net_handle_peer_status(Tbl *conn, s32 arg1, u32 arg2, u8 *message) {
    Ent *peer;
    s32 host_index;

    if (conn == 0) {
        return -1;
    }
    if (arg2 >= 256) {
        return -1;
    }
    peer = (Ent *)dme_get_client((s32 *)conn, message[1]);
    if (peer == 0) {
        return -1;
    }
    if (peer->f20 == 0) {
        return -1;
    }
    host_index = conn->f404;
    peer->fC = message[0];
    if (host_index == 0x100) {
        return -1;
    }
    dme_send_peer_description(conn, message[1]);
    if (conn->slots[host_index]->fC == 5) {
        net_assign_peer_ranges(conn, message[1], message[2], message[3]);
    }
    return 4;
}
