/* cflags: @ee296 -O2 -G0 -fno-gcse */
/*
 * PAL near match. SIZE ours 552 / disc 564.
 *
 * The span append and broadcast loop still differ in address setup and branch delay slots.
 * The span list must have capacity for an extra header and the selected-peer buffer must fit the active peer count. Share these views with 01EB81C0 and the other peers.
 * 0/4 checked references match at their offsets. 4/4 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EB7F88 nonmatching/pal/net/func_01EB7F88.c --diff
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
    u8 pad36[0x50 - 0x36];
} PalNetPeer;

typedef struct {
    void *transport;
    u8 pad04[0x184 - 4];
    PalNetPeer *peers;
    u8 pad188[8];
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
    u8 pad1C0[0x1E0 - 0x1C0];
    u16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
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

static inline void add_span(PalNetSpans *spans, u16 *header)
{
    if (spans->count < 8) {
        PalNetSpan *span = &spans->v[spans->count];
        span->size = sizeof(*header);
        span->data = header;
        spans->total += sizeof(*header);
        spans->count++;
    }
}

static inline void remove_span(PalNetSpans *spans)
{
    spans->count--;
    spans->total -= spans->v[spans->count].size;
}

/* Sends a header and payload to one peer or to all enabled peers. */
s32 func_01EB7F88(PalNetPeerState *state, u16 index, u16 flags, PalNetSpans *spans)
{
    u16 header;
    s32 result = 2;
    s32 selected_count = 0;
    s32 forward = 0;

    if (state != NULL) {
        flags |= 0x8000;
        header = func_01EB8E98(10, (u16)(spans->total + 2));
        add_span(spans, &header);
        if (index == 0xFFFF) {
            u16 count = state->peer_count;
            u16 i = 0;
            PalNetPeer *peer = state->peers;

            if (count != 0) {
                PalNetPeer **selected = state->selected;
                u16 force = flags & 0x4000;
                do {
                    if (peer->f14 != 0) {
                        if (peer->f18 == 0 || force != 0 || state->f1BC == 0) {
                            if ((u32)peer->state - 3 < 2) {
                                *selected++ = peer;
                                selected_count++;
                            }
                        } else {
                            forward = 1;
                        }
                    }
                    peer++;
                    i++;
                } while (i < count);
            }
            result = func_01EBAEE0(state, state->selected, selected_count, flags, spans);
            if (result != 0 && result != 0xD2F3) {
                return result;
            }
            result = 0;
            if (forward != 0) {
                result = func_01EBEE20(state->transport, flags, spans);
                if (result != 0) {
                    return result;
                }
            }
        } else {
            PalNetPeer *peer;
            if (index >= state->peer_count) {
                return 0xD4E6;
            }
            peer = &state->peers[index];
            result = 0xD2F3;
            if ((u32)peer->state - 3 < 2) {
                result = func_01EBAE58(state, peer, flags, spans);
            }
        }
        remove_span(spans);
    }
    return result;
}
