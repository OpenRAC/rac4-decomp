/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 36/204 (14 words differ).
 *
 * Peer reset stores and the two indirect calls use a different schedule and register allocation.
 * The self-contained peer view is the tested layout for this draft. Reconcile its extra fields with the shared PAL peer header before landing.
 * 2/2 checked references match at their offsets; 0 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EB7798 nonmatching/pal/net/func_01EB7798.c --diff
 */
#include "common.h"

#ifndef PAL_NET_PEERS_H
#define PAL_NET_PEERS_H

#include "common.h"

typedef struct {
    s32 state;
    void *first;
    void *second;
    s32 first_pending;
    s32 second_pending;
    u8 pad14[0x20];
    u16 f34;
    u8 pad36[0x1A];
} PalNetPeer;

typedef struct {
    void *transport;
    u8 pad04[0x180];
    PalNetPeer *peers;
    u8 pad188[0x14];
    u16 peer_count;
    u8 pad19E[4];
    u16 f1A2;
    u16 f1A4;
    u8 pad1A6[2];
    s32 f1A8;
    u8 f1AC[0x34];
    u16 f1E0;
} PalNetPeerState;

#endif


typedef struct {
    u8 bytes[0x40];
} PalNetNotice;

typedef struct {
    u8 pad00[0x24];
    void (*dispatch)(s32, s32, PalNetNotice *);
    u8 pad28[0x2C];
    void (*build)(PalNetNotice *);
} PalNetCallbacks;

extern PalNetCallbacks *D_00168220;
extern s32 func_01EB9880(u8 *state, s32 *type, u16 *index);

/* Starts the first peer when no eligible entry is active and dispatches a notice. */
s32 func_01EB7798(PalNetPeerState *state, s16 *out)
{
    PalNetNotice notice;
    u16 index = 0xFFFE;
    s32 type = 0;
    PalNetPeer *peer; PalNetCallbacks **callbacks; PalNetCallbacks *methods;
    s32 result;

    if (out == NULL) return 2;
    {
        *out = -2;
        if (state == NULL) return 2; {
            func_01EB9880((u8 *)state, &type, &index);
            callbacks = &D_00168220; result = 0xD4E7;
            if (type == 0) {
                peer = state->peers;
                peer->f34 = state->f1E0;
                *out = 0;
                peer->state = 9; methods = *callbacks;
                state->f1A2 = 0;
                peer->first = NULL;
                peer->second = NULL;
                state->f1A4 = 0;
                if (methods != NULL) {
                    methods->build(&notice);
                    (*callbacks)->dispatch(-1, 0, &notice);
                }
                result = 0;
            }
        }
    }
    return result;
}
