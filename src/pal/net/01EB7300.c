/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"

/* Aggregates the active records' transfer totals and progress. */
s32 func_01EB7300__pal(PalNetPeerState *context, u32 *bytes, u32 *unused, u32 *progress, u32 *other_progress)
{
    u32 total = 0;
    u32 copied = 0;
    u32 samples = 0;
    PalNetPeer *record;
    s32 result = 2;
    u16 i;
    u32 a = 0;
    u32 b = 0;
    u32 c = 0;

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
    record = context->peers;
    *bytes = 0;
    *other_progress = 0;
    *progress = 0;
    for (i = 0; i < context->peer_count; ++i, ++record) {
        if (record->first != NULL && record->first_pending != 0) {
            if (func_01EBDF10(context->transport, record->first, 0, &a, &b, &c) != 0)
                goto finish;
            total += a;
            copied += b;
            if (func_01EBDF10(context->transport, record->first, 1, &a, &b, &c) != 0)
                goto finish;
            samples += a;
            samples += b;
        }
        if (record->second != NULL && record->second_pending != 0) {
            if (func_01EBDF10(context->transport, record->second, 0, &a, &b, &c) != 0)
                goto finish;
            total += a;
            copied += b;
            if (func_01EBDF10(context->transport, record->second, 1, &a, &b, &c) != 0)
                goto finish;
            samples += a;
            samples += b;
        }
    }
    *bytes = copied;
    *unused = 0;
    if (total != 0) {
        *progress = copied * 100U / total;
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
