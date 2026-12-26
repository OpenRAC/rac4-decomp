/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004C1F30 (src/levels/39_multiplayer_menu/L39_004C1EE0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

/* Mark both shutdown directions complete on ssl and return 1. */
s32 ssl2_shutdown(s32 *ssl) {
    ssl[11] = 3;
    return 1;
}
