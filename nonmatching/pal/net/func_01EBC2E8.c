/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. Stock verdict: BYTES 9/364 (8 words differ).
 * Positional PAL relocation audit: 1/1 references agree in both carriers.
 * The initial rank loop uses a different register order and branch form.
 * The group uses 0x18-byte records and a valid peer pointer array. The rank lookup must be in
 * its supported table domain and produce three signed byte ranks on success.
 * The existing 01EBA680 caller supplies a legacy fourth argument. PAL 01EBC2E8 consumes the
 * first three.
 * From the clone root:
 * python tools/check_func.py --version pal func_01EBC2E8__pal nonmatching/pal/net/func_01EBC2E8.c --diff
 */
#include "pal/net_peers.h"

typedef struct PalNetPeerGroup {
    PalNetPeer **by_index;
    PalNetPeer *selected[3];
    u32 mode;
    s32 f14;
} PalNetPeerGroup;

extern s32 func_01EBBE48(PalNetPeerState *, u32, u16, const s8 **);

/* Maps three table ranks back to peer pointers in the group. */
s32 func_01EBC2E8__pal(PalNetPeerState *arg0, PalNetPeerGroup *arg1, u16 arg2) {
    u32 t = arg2 & 0xFFFF;
    u16 sel = 0xFFFE;
    const s8 *res = NULL;
    u32 i;
    u32 n;
    u32 k;
    s8 m;
    s32 r;

    for (i = 0, n = 0; i < arg0->peer_count; i++) {
        if (arg1->by_index[i] == 0) {
            continue;
        }
        if (t == i) {
            sel = n;
            break;
        }
        n++;
    }

    r = func_01EBBE48(arg0, arg1->mode, sel, &res);
    if (r != 0) {
        return r;
    }

    for (k = 0; k < 3; k++) {
        if (res[k] == -1) {
            arg1->selected[k] = 0;
        } else {
            m = 0;
            for (i = 0; i < arg0->peer_count; i++) {
                if (arg1->by_index[i] == 0) {
                    continue;
                }
                if (m == res[k]) {
                    arg1->selected[k] = arg1->by_index[i];
                    break;
                }
                m++;
            }
        }
    }
    return 0;
}
