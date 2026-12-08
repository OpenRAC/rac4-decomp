/* cflags: @ee296 -O2 -G0 -fno-gcse */
/*
 * PAL near match. SIZE ours 656 / disc 660.
 *
 * The material difference begins with the branch to the final clock response and its stack-address setup.
 * The third incoming register is masked to u16. The notice callback supplies its output payload before the send. Extend the landed peer types without changing the existing offsets or the 0x50-byte stride.
 * 11/14 checked references match at their offsets. 3/3 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EB90C8 nonmatching/pal/net/func_01EB90C8.c --diff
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

typedef struct {
    u8 pad00[0x28];
    void (*collect)(s32, s32, u8 *);
} PalNetPeerCallbacks;

extern PalNetPeerCallbacks *D_00168220;
extern s32 func_01EBCFD8(PalNetPeerState *, u16, u16);
extern s32 func_01EBB030(PalNetPeerState *, u32);
extern s32 func_01EA9828(u8 *out, s32 value);
extern s32 func_01EA9888(u8 *out, u32 value);
extern s32 func_01EABC10(u32 *out);

/* Completes the peer transition, announces it and sends an initial clock packet. */
void func_01EB90C8(PalNetPeerState *state, PalNetPeer *peer, u16 index)
{
    PalNetSpans spans;
    struct {
        u16 header;
        u8 payload[0x40];
    } notice;
    u8 clock_packet[10];
    u32 stamp;
    u16 assigned = state->f1A4;
    u16 current = state->f1A2;
    s32 initial = peer->state;

    if (initial == 2) {
        peer->state = 3;
        if (current == assigned) {
            PalNetPeer *other;
            u16 i;
            PalNetPeerCallbacks *callbacks;

            if (peer->f34 == 0) {
                state->f1E0++;
                peer->f34 = state->f1E0;
            }
            if (func_01EBCFD8(state, current, index) != 0) {
                return;
            }
            other = state->peers;
            {
                u16 count = state->peer_count;
                for (i = 0; i < count; i++) {
                    s32 other_state = other->state;
                    other++;
                    if (other_state == 3 && i != index && i != assigned) {
                        if (func_01EBCFD8(state, i, index) != 0) return;
                        if (func_01EBCFD8(state, index, i) != 0) return;
                        count = state->peer_count;
                    }
                }
            }
            if (func_01EBCFD8(state, index, index) != 0) {
                return;
            }
            callbacks = D_00168220;
            if (callbacks != NULL) {
                notice.header = func_01EB8E98(17, sizeof(notice));
                callbacks->collect(-1, 0, notice.payload);
                spans.count = 0;
                spans.total = 0;
                spans.v[spans.count].data = &notice;
                spans.v[spans.count].size = sizeof(notice);
                spans.total += sizeof(notice);
                spans.count++;
                if (func_01EBAE58(state, peer, 0xF000, &spans) != 0) {
                    return;
                }
            }
        }
    } else if (initial == 1) {
        peer->state = 4;
    } else {
        return;
    }
    if (func_01EBB030(state, index) == 0) {
        if (state->peer_changed != NULL) {
            state->peer_changed(state->callback_data, index);
        }
        if (assigned == current) {
            func_01EA9888(clock_packet + 2, 0);
            func_01EABC10(&stamp);
            func_01EA9888(clock_packet + 6, stamp);
            func_01EA9828(clock_packet, func_01EB8E98(15, sizeof(clock_packet)));
            spans.count = 0;
            spans.total = 0;
            spans.v[spans.count].data = clock_packet;
            spans.v[spans.count].size = sizeof(clock_packet);
            spans.total += sizeof(clock_packet);
            spans.count++;
            func_01EBAE58(state, &state->peers[index], 0xF000, &spans);
        }
    }
}
