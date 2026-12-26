/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct NetPeerSlot {
    s32 f0;
    s32 first_connection;
    s32 second_connection;
    u8 pad[0x50 - 12];
} NetPeerSlot;

typedef struct NetPeerGroup {
    u8 pad0[0x184];
    NetPeerSlot *peers;
    u8 pad1[0x14];
    u16 capacity;
} NetPeerGroup;

/* Stores in *out_kind which transport of peer peer_index is open: 0 for the first, 1 when only the second
   is, -1 for neither. Returns 0, 2 for NULL or 0xD4E6 past the end. */
s32 net_peer_get_transport_kind(NetPeerGroup *group, s32 peer_index, s32 *out_kind) {
    NetPeerSlot *peer;
    u32 idx;

    idx = peer_index & 0xFFFF;
    *out_kind = -1;
    if (group == NULL) {
        return 2;
    }
    if (idx >= group->capacity) {
        return 0xD4E6;
    }
    peer = (NetPeerSlot *)(idx * 0x50 + (u32)group->peers);
    if (peer->first_connection != 0) {
        *out_kind = 0;
    } else if (peer->second_connection != 0) {
        *out_kind = 1;
    }
    return 0;
}
