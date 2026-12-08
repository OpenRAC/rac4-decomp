/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 4/608 (1 words differ).
 *
 * Retain p2.c. BYTES 4/608, one instruction, eight variants. Using the established
 * PalNetPeerState and PalNetPeer types plus separate pointer validation preserves the entire
 * retail body except +0x64. GCC copies the third argument from $a2, whereas retail reloads it
 * from the already populated stack spill. The wording and profile tests did not restore that
 * reload. The stock audit resolves all four 01EBDF10 calls at the single PAL main placement.
 * The peer table needs peer_count initialized entries. Each active transport pointer needs the
 * matching kind-0xD counters with nonzero denominators as required by the existing metric
 * helper. The caller must supply four valid outputs which remain writable throughout the scan.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EB7300 nonmatching/pal/net/func_01EB7300.c --diff
 */
#include "pal/net_peers.h"

extern s32 func_01EBDF10(s32, u8 *, s32, u32 *, u32 *, u32 *);

/* Aggregates the active records' transfer totals and progress. */
s32 func_01EB7300(PalNetPeerState *context, u32 *bytes, u32 *unused, u32 *progress, u32 *otherProgress)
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
        goto done;
    if (bytes == NULL)
        goto done;
    if (unused == NULL)
        goto done;
    if (progress == NULL)
        goto done;
    if (otherProgress == NULL)
        goto done;
    *unused = 0;
    record = context->peers;
    *bytes = 0;
    *otherProgress = 0;
    *progress = 0;
    for (i = 0; i < context->peer_count; ++i, ++record) {
        if ((u8 *)record->first != NULL && record->first_pending != 0) {
            if (func_01EBDF10((s32)context->transport, (u8 *)record->first, 0, &a, &b, &c) != 0)
                goto finish;
            total += a;
            copied += b;
            if (func_01EBDF10((s32)context->transport, (u8 *)record->first, 1, &a, &b, &c) != 0)
                goto finish;
            samples += a;
            samples += b;
        }
        if ((u8 *)record->second != NULL && record->second_pending != 0) {
            if (func_01EBDF10((s32)context->transport, (u8 *)record->second, 0, &a, &b, &c) != 0)
                goto finish;
            total += a;
            copied += b;
            if (func_01EBDF10((s32)context->transport, (u8 *)record->second, 1, &a, &b, &c) != 0)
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
        *otherProgress = 0U / samples;
        if (*otherProgress > 100)
            *otherProgress = 100;
    } else {
        *otherProgress = 0;
    }
finish:
    result = 0;
done:
    return result;
}
