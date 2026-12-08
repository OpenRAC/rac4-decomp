#ifndef PAL_NET_PEERS_H
#define PAL_NET_PEERS_H

#include "common.h"

typedef struct PalNetTransportPeer PalNetTransportPeer;

typedef struct {
    u8 pad00[4];
    PalNetTransportPeer *first;
    PalNetTransportPeer *second;
    s32 first_pending;
    s32 second_pending;
    u8 pad14[0x50 - 0x14];
} PalNetPeer;

typedef struct {
    void *transport;
    u8 pad04[0x184 - 4];
    PalNetPeer *peers;
    u8 pad188[0x19C - 0x188];
    u16 peer_count;
    u8 pad19E[0x1A8 - 0x19E];
    s32 f1A8;
    u32 f1AC[2];
} PalNetPeerState;

void func_01EBE4D8(void *transport, PalNetTransportPeer *peer);

#endif
