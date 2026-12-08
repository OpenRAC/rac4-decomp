/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. Stock verdict: BYTES 13/356 (6 words differ).
 * Positional PAL relocation audit: 4/4 references agree in both carriers.
 * The generation field load and the final comparison registers are scheduled differently.
 * The group slots and peer pointer table must cover the selected index and active peer count.
 * The 4-byte broadcast span uses the native trailing padding byte, whose value is unspecified.
 * The broadcast passes a real PalNetSpans pointer in its fifth argument. Reconcile 01EBAEE0
 * and the private group-slot view with the shared peer types before landing.
 * From the clone root:
 * python tools/check_func.py --version pal func_01EB87A0__pal nonmatching/pal/net/func_01EB87A0.c --diff
 */
#include "pal/net_peers.h"

extern void *func_0011A518(void *, s32, u32);
extern s32 func_01EB9880(PalNetPeerState *, s32 *, u16 *);
extern s32 func_01EBAEE0(PalNetPeerState *, PalNetPeer **, u32, u16, PalNetSpans *);

/* Clears the selected group and broadcasts its removal when the active peer is valid. */
s32 func_01EB87A0__pal(PalNetPeerState *state, u8 index) {
    struct { u16 f0; u8 f2; } msg;
    PalNetSpans l;
    u8 *arg0 = (u8 *)state;
    u16 sp60;
    s32 sp64;
    u8 idx;
    u8 *tmp;
    s32 r;
    s32 v;
    u32 i;

    idx = index;
    sp60 = 0xFFFE;
    sp64 = 0;
    r = 2;
    if (arg0 == NULL) {
        return r;
    }
    if (idx >= *(u32 *)(arg0 + 0x1D8)) {
        return r;
    }
    r = 3;
    if (*(u8 **)(arg0 + 0x188) == NULL) {
        return r;
    }
    tmp = *(u8 **)(arg0 + 0x188) + idx * 0x18;
    func_01EB9880(state, &sp64, &sp60);
    if (sp60 < state->peer_count) {
        if (*(u8 *)(arg0 + 0x18C) == idx) {
            *(u8 *)(arg0 + 0x18C) = 0xFF;
        }
        msg.f0 = func_01EB8E98(8, 4);
        msg.f2 = idx;
        l.count = 0;
        l.total = 0;
        l.v[l.count].data = &msg;
        l.v[l.count].size = 4;
        l.total += 4;
        l.count++;
        r = func_01EBAEE0(state, NULL, 0, 0xF000, &l);
        if (r != 0 && r != 0xD2F3) {
            return r;
        }
    }
    {
        u16 cnt = *(u16 *)(arg0 + 0x19C);
        s32 *p;
        i = 0;
        if (cnt != 0) {
            p = *(s32 **)tmp;
            do {
                i++;
                *p = 0;
                p += 1;
            } while (i < cnt);
        }
    }
    func_0011A518(tmp + 4, 0, 0xC);
    *(s32 *)(tmp + 0x10) = 0;
    v = *(s32 *)(arg0 + 0x1DC);
    r = 0;
    *(s32 *)(tmp + 0x14) = v;
    return r;
}
