/* cflags: @ee296 -O2 -G0 -fno-gcse */
/*
 * PAL near match. SIZE ours 692 / disc 696.
 *
 * The packet header, source index and result use different stack locations. The indexed-recipient loop also has a different delay-slot structure.
 * Valid group, recipient and channel bounds and span capacity are required. The selected draft uses the existing 01EA97E0 s32 value declaration.
 * 0/9 checked references match at their offsets. 9/9 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EB8BE0 nonmatching/pal/net/func_01EB8BE0.c --diff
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

extern s32 func_01EB9880(u8 *state, s32 *type, u16 *index);
extern s32 func_01EA9828(u8 *out, s32 value);
extern s32 func_01EA97E0(u8 *out, s32 value);

/* Prepares the group header and submits the packet to its current recipients. */
s32 func_01EB8BE0(PalNetPeerState *state, u8 group_id, u8 channel, u16 flags,
                  u8 subtype, PalNetSpans *spans)
{
    u8 header[8];
    u16 source = 0xFFFE;
    struct {
        PalNetPeer *shortlist[4];
        s32 value;
    } result;
    result.value = 0;

    if (state == NULL) return 2;
    if (group_id >= state->group_count || channel >= 4 || spans == NULL) {
        return 2;
    }
    func_01EB9880((u8 *)state, &result.value, &source);
    if (source >= state->peer_count) {
        return 0xD4ED;
    }
    if (state->groups != NULL) {
        PalNetGroup *group = &state->groups[group_id];
        u16 sequence;

        func_01EA9828(header, func_01EB8E98(11, (u16)(spans->total + 8)));
        sequence = state->peers[source].sent[channel]++;
        func_01EA9828(header + 2, sequence);
        func_01EA9828(header + 4, source);
        func_01EA97E0(header + 6, group_id | (channel << 6));
        func_01EA97E0(header + 7, ((subtype & 0xF) << 4) | (flags & 0xF));
        if (spans->count < 8) {
            PalNetSpan *span = &spans->v[spans->count];
            span->size = sizeof(header);
            span->data = header;
            spans->total += sizeof(header);
            spans->count++;
        }
        if (&state->peers[source] != group->by_index[source]) {
            return 0xD4EE;
        }
        if (group->mode == 1) {
            s32 n = 0;
            u32 i;
            for (i = 0; i < 3; i++) {
                if (group->shortlist[i] != NULL) {
                    result.shortlist[n++] = group->shortlist[i];
                }
            }
            func_01EBAEE0(state, result.shortlist, n, flags, spans);
        } else if (group->mode == 0) {
            u32 i = 0;
            s32 n = 0;
            for (; i < state->peer_count; i++) {
                if (i != source && group->by_index[i] != NULL) {
                    state->selected[n++] = group->by_index[i];
                }
            }
            func_01EBAEE0(state, state->selected, n, flags, spans);
        }
    }
    return 0;
}
