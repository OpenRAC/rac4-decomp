/* Reference: OpenRAC/rac3-decomp@cd0e7c20fd8a93116566ba2e024fa2f3536bd30c
 * src/frontbin/39A6E0.c func_0039E788.
 * Independently reconstructed from RAC4 PAL retail. */
#include "common.h"
#include "names/game.h"

extern u16 save_checksum_bounded(const void *, s32);
/* Returns nonzero when a saved block (size word, checksum word, data) has a nonzero checksum
   that matches its data. */
s32 save_checksum_ok(const s32 *packet)
{
    s32 result = 0;
    s32 checksum = packet[1];
    s32 size = packet[0];
    if (checksum != 0)
        result = save_checksum_bounded(packet + 2, size) == checksum;
    return result;
}
