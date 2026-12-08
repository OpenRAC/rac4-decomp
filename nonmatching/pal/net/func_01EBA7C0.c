/* cflags: @ee296 -O2 -G0 -fno-gcse */
/*
 * PAL near match. SIZE ours 612 / disc 632.
 *
 * The 0xD0 PAL frame and the short-list iteration still differ, including where decoded group bytes and sequence are staged.
 * The caller must validate the packet length and the decoded group and peer indices. The receive callback takes eight arguments and may cause the final peer-table reload.
 * 0/5 checked references match at their offsets. 5/5 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EBA7C0 nonmatching/pal/net/func_01EBA7C0.c --diff
 */
#include "common.h"

typedef struct PalNetTransportPeer PalNetTransportPeer;

typedef struct {
    s32 state;
    PalNetTransportPeer *first;
    PalNetTransportPeer *second;
    s32 first_pending;
    s32 second_pending;
    s32 f14;
    s32 f18;
    u8 pad1C[0x34 - 0x1C];
    u16 f34;
    u16 received[4];
    u16 sent[4];
    u8 pad46[0x50 - 0x46];
} PalNetPeer;

typedef struct {
    PalNetPeer **by_index;
    PalNetPeer *shortlist[3];
    u8 pad10[4];
    s32 mode;
} PalNetGroup;

typedef struct {
    void *transport;
    u8 pad04[0x184 - 4];
    PalNetPeer *peers;
    PalNetGroup *groups;
    u8 pad18C[4];
    PalNetPeer **selected;
    u8 pad194[8];
    u16 peer_count;
    u8 pad19E[4];
    u16 f1A2;
    u16 f1A4;
    u8 pad1A6[2];
    s32 f1A8;
    u32 f1AC[2];
    u8 pad1B4[8];
    s32 f1BC;
    u8 pad1C0[0x18];
    u32 group_count;
    u8 pad1DC[4];
    u16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    void (*receive)(u16, u8, u32, u8, u16, u8 *, s32, void *);
    u8 pad1F0[0x20];
    void (*peer_changed)(void *, u16);
    u8 pad214[4];
    void *callback_data;
} PalNetPeerState;

typedef struct {
    void *data;
    s32 size;
} PalNetSpan;

typedef struct {
    PalNetSpan v[8];
    s32 total;
    s32 count;
} PalNetSpans;

extern s32 func_01EB8E98(s32 type, s32 length);
extern s32 func_01EBAE58(PalNetPeerState *, PalNetPeer *, u16, PalNetSpans *);
extern s32 func_01EBAEE0(PalNetPeerState *, PalNetPeer **, u32, u16, PalNetSpans *);
extern s32 func_01EBEE20(void *transport, s32, PalNetSpans *);

extern s32 func_01EA9850(u8 *input, u16 *out);
extern s32 func_01EA9800(u8 *input, u8 *out);

/* Dispatches the group payload and forwards new sequences to the other entries. */
s32 func_01EBA7C0(PalNetPeerState *state, u16 source, u8 *packet, s32 size)
{
    struct {
        u16 header;
        u16 sequence;
        u16 origin;
        u8 group_id;
        u8 pad07;
        u16 flags;
        u8 pad0A[6];
        PalNetPeer *selected[4];
    } decoded;
    u8 subtype;
    PalNetSpans spans;
    u32 channel;
    u8 *payload;
    s32 n = 0;

    spans.count = 0;
    spans.total = 0;
    spans.v[spans.count].data = packet;
    spans.v[spans.count].size = size;
    spans.total += size;
    spans.count++;
    func_01EA9850(packet + 2, &decoded.sequence);
    func_01EA9850(packet + 4, &decoded.origin);
    func_01EA9800(packet + 6, &decoded.group_id);
    channel = decoded.group_id >> 6;
    payload = packet + 8;
    decoded.group_id &= 0x3F;
    func_01EA9800(packet + 7, &subtype);
    decoded.flags = subtype & 0xF;
    subtype >>= 4;
    if (state->groups != NULL) {
        PalNetGroup *group = &state->groups[decoded.group_id];
        PalNetPeer *peers = state->peers;
        if (group->by_index[source] == &peers[source]) {
            if (group->mode == 1) {
                u16 *prior = &peers[decoded.origin].received[channel];
                u32 i;
                if ((s16)(*prior - decoded.sequence) >= 0) {
                    if (*prior < 0x7FFF && (decoded.sequence & 0x8000)) {
                        *prior = decoded.sequence;
                    } else {
                        return 0;
                    }
                }
                for (i = 0; i < 3; i++) {
                    PalNetPeer *item = group->shortlist[i];
                    if (item != &peers[source] && item != &peers[decoded.origin] && item != NULL) {
                        decoded.selected[n++] = item;
                    }
                }
                if (n > 0) {
                    func_01EBAEE0(state, decoded.selected, n, decoded.flags, &spans);
                }
            }
            state->receive(decoded.origin, decoded.group_id, channel, subtype, decoded.sequence, payload,
                           size - 8, state->callback_data);
            state->peers[decoded.origin].received[channel] = decoded.sequence;
        }
    }
    return 0;
}
