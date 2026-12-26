/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004BB490 (src/levels/39_multiplayer_menu/L39_004BB3F0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

/* Install the callback that observes I/O on bio. */
void bio_set_callback(void *bio, s32 callback) {
    *(s32 *)((u8 *)bio + 0x4) = callback;
}
