/* cflags: @ee296 -O2 -G0 -fno-expensive-optimizations -fno-gcse */
/*
 * PAL SCES_532.85 near miss. SIZE ours 260 / disc 152.
 * Historical compiled precursor: BYTES 8/152 (2 words differ).
 *
 * The archive uses the byte-copy helper to read the peer status. The precursor had a delay-slot scheduling difference. Its callers consume
 * both output parameters. The owner must provide a valid peer array and writable status and
 * index outputs.
 *
 * The archive reads the status through the byte-copy helper instead of aliasing the peer's
 * existing padding field.
 *
 * Reproduce from the clone root:
 *   python3 tools/check_func.py --version pal func_01EB9880__pal nonmatching/pal/net/func_01EB9880.c --diff
 */
#include "pal/net_peers.h"

extern void *func_0011A370(void *out, const void *in, u32 size);

/* Scan backward for the final peer in states 7 through 9 or state 1. */
void func_01EB9880__pal(void *context, s32 *out_status, u16 *out_index)
{
    s32 index;
    s32 status = 0;

    *out_index = 0xFFFE;
    *out_status = 0;
    index = ((PalNetPeerState *)context)->peer_count;
    if (index-- > 0) {
        context = (void *)((((u32)index * 5u) << 4) + (u32)((PalNetPeerState *)context)->peers);

        func_0011A370(&status, context, sizeof(status));
        if ((u32)status - 7u >= 3u) do {
            if (status == 1) {
                *out_status = 7;
                return;
            }
            {
                s32 previous = index;
                index--;
                if (previous <= 0) {
                    break;
                }
            }
            context = (PalNetPeer *)context - 1;
            func_0011A370(&status, context, sizeof(status));
        } while ((u32)status - 7u >= 3u);
    }
    if (index >= 0) {
        *out_status = status;
        *out_index = index;
    }
}
