/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"

/* Adds the sizes of the two entries of record arg1 into the totals arg2..arg5; 2 on bad arguments, else 0. */
s32 func_01EB7560(PalNetPeerState *arg0, u16 arg1, u32 *arg2, u32 *arg3, u32 *arg4, u32 *arg5) {
    u32 sp0 = 0;
    u32 sp4 = 0;
    u32 sp8 = 0;

    if (arg0 == NULL) return 2;
    if (arg1 >= arg0->peer_count) return 2;
    if (arg2 == NULL) return 2;
    if (arg4 == NULL) return 2;
    if (arg3 == NULL) return 2;
    if (arg5 == NULL) return 2;
    *arg3 = 0;
    *arg2 = 0;
    *arg5 = 0;
    *arg4 = 0;
    if (arg0->peers[arg1].first != NULL) {
        if (func_01EBDF10(arg0->transport, arg0->peers[arg1].first, 0, &sp0, &sp4, &sp8) != 0) return 0;
        *arg3 += sp0;
        *arg2 += sp4;
        if (func_01EBDF10(arg0->transport, arg0->peers[arg1].first, 1, &sp0, &sp4, &sp8) != 0) return 0;
        *arg5 += sp0;
        *arg4 += sp4;
    }
    if (arg0->peers[arg1].second != NULL) {
        if (func_01EBDF10(arg0->transport, arg0->peers[arg1].second, 0, &sp0, &sp4, &sp8) != 0) return 0;
        *arg3 += sp0;
        *arg2 += sp4;
        if (func_01EBDF10(arg0->transport, arg0->peers[arg1].second, 1, &sp0, &sp4, &sp8) != 0) return 0;
        *arg5 += sp0;
        *arg4 += sp4;
    }
    return 0;
}
