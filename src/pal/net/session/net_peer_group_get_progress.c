/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"
#include "names/pal/net.h"

/* Sums the transfer counts of every pending peer transport: stores the bytes done in *bytes and
   the percentage done in *progress. *unused and *other_progress are always 0. Returns 0, or 2
   for a NULL argument. */
s32 net_peer_group_get_progress(PalNetPeerState *context, u32 *bytes, u32 *unused, u32 *progress, u32 *other_progress)
{
    u32 total_bytes = 0;
    u32 done_bytes = 0;
    u32 samples = 0;
    PalNetPeer *peer;
    s32 result = 2;
    u16 i;
    u32 size = 0;
    u32 done = 0;
    u32 percent = 0;

    if (context == NULL)
        return result;
    if (bytes == NULL)
        return result;
    if (unused == NULL)
        return result;
    if (progress == NULL)
        return result;
    if (other_progress == NULL)
        return result;
    *unused = 0;
    peer = context->peers;
    *bytes = 0;
    *other_progress = 0;
    *progress = 0;
    for (i = 0; i < context->peer_count; ++i, ++peer) {
        if (peer->first != NULL && peer->first_pending != 0) {
            if (net_connection_get_queue_stats(context->transport, peer->first, 0, &size, &done, &percent) != 0)
                goto finish;
            total_bytes += size;
            done_bytes += done;
            if (net_connection_get_queue_stats(context->transport, peer->first, 1, &size, &done, &percent) != 0)
                goto finish;
            samples += size;
            samples += done;
        }
        if (peer->second != NULL && peer->second_pending != 0) {
            if (net_connection_get_queue_stats(context->transport, peer->second, 0, &size, &done, &percent) != 0)
                goto finish;
            total_bytes += size;
            done_bytes += done;
            if (net_connection_get_queue_stats(context->transport, peer->second, 1, &size, &done, &percent) != 0)
                goto finish;
            samples += size;
            samples += done;
        }
    }
    *bytes = done_bytes;
    *unused = 0;
    if (total_bytes != 0) {
        *progress = done_bytes * 100U / total_bytes;
        if (*progress > 100)
            *progress = 100;
    } else {
        *progress = 0;
    }
    if (samples != 0) {
        *other_progress = 0U / samples;
        if (*other_progress > 100)
            *other_progress = 100;
    } else {
        *other_progress = 0;
    }
finish:
    result = 0;
    return result;
}
