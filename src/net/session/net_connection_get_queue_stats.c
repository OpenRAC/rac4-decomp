/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"
#include "names/net.h"

// Reads two counters of a kind-0xD record (selected by direction) into out_total/out_used and stores their percentage, capped at 100, in out_percent.
s32 net_connection_get_queue_stats(void *endpoint, PalNetTransportPeer *peer, s32 direction, u32 *out_total, u32 *out_used, u32 *out_percent) {
    u8 *connection = (u8 *)peer;

    if (endpoint == NULL) {
        return 0xD2F2;
    }
    if (connection == NULL) {
        return 0xD2F3;
    }
    if (*(s32 *)connection != 0xD) {
        return 0xD2F3;
    }
    if (direction == 0) {
        if (out_total != NULL) {
            *out_total = *(u32 *)(connection + 0x14);
        }
        if (out_used != NULL) {
            *out_used = *(u32 *)(connection + 0x18);
        }
        if (out_percent != NULL) {
            *out_percent = *(u32 *)(connection + 0x18) * 100 / *(u32 *)(connection + 0x14);
            if (*out_percent > 100) {
                *out_percent = 100;
            }
        }
        return 0;
    }
    if (direction != 1) {
        return 2;
    }
    if (out_total != NULL) {
        *out_total = *(u32 *)(connection + 0x24);
    }
    if (out_used != NULL) {
        *out_used = *(u32 *)(connection + 0x28);
    }
    if (out_percent != NULL) {
        *out_percent = *(u32 *)(connection + 0x28) * 100 / *(u32 *)(connection + 0x24);
        if (*out_percent > 100) {
            *out_percent = 100;
        }
    }
    return 0;
}
