/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/net.h"

typedef struct {
    u8 b[8];
} P8;

typedef struct NetPeerSlot {
    s32 f0;
    void *f4;
    void *f8;
    u8 padC[0x1C];
    P8 f28;
    s32 f30;
    u8 pad34[0x50 - 0x34];
} NetPeerSlot;

typedef struct NetPeerGroup {
    void *f0;
    u8 pad4[0x180];
    NetPeerSlot *f184;
    u8 pad188[0x14];
    u16 f19C;
} NetPeerGroup;

extern s32 net_connection_get_address(void *a, void *r, void *out, s32 *out2);

/* Gets the address record of peer peer_index for transport `transport` (0 or 1): from the transport when it
   exists, else the peer's stored default. Returns 0, 2 on bad arguments or 0xD4E6 past the end. */
s32 func_01EB7160(NetPeerGroup *group, s32 peer_index, s32 transport, P8 *out_record, s32 *out_word) {
    NetPeerSlot *peer;
    void *conn;
    u32 idx;
    s32 error;

    idx = peer_index & 0xFFFF;
    if (group == NULL) {
        return 2;
    }
    if (idx >= group->f19C) {
        return 0xD4E6;
    }
    if (transport == 0) {
        peer = (NetPeerSlot *)(idx * 0x50 + (u32)group->f184);
        conn = peer->f4;
        if (conn != NULL) {
            error = net_connection_get_address(group->f0, conn, out_record, out_word);
            if (error != 0) {
                return error;
            }
        } else {
            *out_record = peer->f28;
            *out_word = peer->f30;
        }
    } else if (transport == 1) {
        peer = (NetPeerSlot *)(idx * 0x50 + (u32)group->f184);
        conn = peer->f8;
        if (conn != NULL) {
            error = net_connection_get_address(group->f0, conn, out_record, out_word);
            if (error != 0) {
                return error;
            }
        } else {
            *out_record = peer->f28;
            *out_word = peer->f30;
        }
    } else {
        return 2;
    }
    return 0;
}
