/* cflags: @ee296 -O2 -G0 -fno-expensive-optimizations */
#include "pal/net_peers.h"

extern s32 func_01EA9828(u8 *out, s32 value);
extern s32 func_01EA9888(u8 *out, u32 value);
extern s32 func_01EABC68(u32 *out);

/* Sends the active peer a six-byte clock packet after it has an assigned peer. */
s32 func_01EBCB40__pal(PalNetPeerState *state)
{
    PalNetSpans spans;
    u8 packet[6];
    u8 *header = packet;
    u8 *payload;
    u32 timestamp;
    u16 active = state->f1A2;
    u16 assigned;

    if (active >= state->peer_count) return 0xD4E6;
    assigned = state->f1A4;
    if (active == assigned) return 0xD4E6;
    if (assigned == 0xFFFE) return 0;
    payload = packet + 2;
    func_01EABC68(&timestamp);
    func_01EA9888(payload, timestamp);
    func_01EA9828(header, func_01EB8E98(15, sizeof(packet)));
    spans.count = 0;
    spans.total = 0;
    spans.v[spans.count].data = header;
    spans.v[spans.count].size = sizeof(packet);
    spans.total += sizeof(packet);
    spans.count++;
    return func_01EBAE58(state, &state->peers[state->f1A2], 0xF000, &spans);
}
