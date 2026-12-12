/* cflags: @ee296 -O2 -G0 -fno-expensive-optimizations -fno-gcse */
#include "common.h"
#include "pal/net_peers.h"

typedef struct {
    s32 status;
    u8 pad04[0x4C];
} PeerStatus;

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

        status = ((PeerStatus *)context)->status;
        if ((u32)status - 7u >= 3u) {
            do {
                if (status == 1) {
                    *out_status = 7;
                    return;
                }
                {
                    s32 previous = index;
                    u32 address = (u32)context;
                    index--;
                    address -= sizeof(PalNetPeer);
                    if (previous <= 0) {
                        break;
                    }
                    context = (void *)address;
                }
                status = ((PeerStatus *)context)->status;
            } while ((u32)status - 7u >= 3u);
        }
    }
    if (index >= 0) {
        *out_status = status;
        *out_index = index;
    }
}
