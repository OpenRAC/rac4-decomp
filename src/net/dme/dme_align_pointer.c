/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

/* Stores base rounded up to the alignment in out. Returns 0, or 0x64 for a missing pointer. */
s32 dme_align_pointer(u32 *out, u32 base, u16 alignment)
{
    u32 remainder;

    if (out == NULL || base == 0) {
        return 0x64;
    }
    *out = base;
    if (alignment >= 2) {
        remainder = base % alignment;
        if (remainder != 0) {
            *out = base + (alignment - remainder);
        }
    }
    return 0;
}
