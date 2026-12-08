#ifndef PAL_NET_PEERS_H
#define PAL_NET_PEERS_H

#include "common.h"

typedef struct PalNetTransportPeer PalNetTransportPeer;

typedef struct PalNetPeer {
    u8 pad00[4];
    PalNetTransportPeer *first;
    PalNetTransportPeer *second;
    s32 first_pending;
    s32 second_pending;
    u8 pad14[0x50 - 0x14];
} PalNetPeer;

typedef struct PalNetPeerState {
    void *transport;
    u8 pad04[0x184 - 4];
    PalNetPeer *peers;
    u8 pad188[0x19C - 0x188];
    u16 peer_count;
    u8 pad19E[0x1A2 - 0x19E];
    u16 f1A2;
    u16 f1A4;
    u8 pad1A6[0x1A8 - 0x1A6];
    s32 f1A8;
    u32 f1AC[2];
    u8 pad1B4[0x1E8 - 0x1B4];
    s32 f1E8;
} PalNetPeerState;

typedef struct PalNetSpan {
    void *data;
    s32 size;
} PalNetSpan;

typedef struct PalNetSpans {
    PalNetSpan v[8];
    s32 total;
    s32 count;
} PalNetSpans;

s32 func_01EBAE58(PalNetPeerState *state, PalNetPeer *peer, u16 key, PalNetSpans *spans);
s32 func_01EB8E98(s32 type, s32 length);
s32 func_01EBCB40(PalNetPeerState *state);
s32 func_01EBCB40__pal(PalNetPeerState *state);
void func_01EBE4D8(void *transport, PalNetTransportPeer *peer);

#endif
