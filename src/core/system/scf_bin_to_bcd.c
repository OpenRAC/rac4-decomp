/* cflags: -mcheck-zero-division */
#include "common.h"
#include "names/core.h"

// Maps a byte through a rounding step of six tenths.
s32 scf_bin_to_bcd(u32 arg0) {
    u32 v = arg0 & 0xFF;

    return (v / 10 * 6 + v) & 0xFF;
}
