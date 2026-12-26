/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004F5870 (src/levels/39_multiplayer_menu/L39_004F5838.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

/* Stores 8 in *p and returns 0 (a block or size query). */
s32 ecb_get_state_size(s32 *size_out) {
    *size_out = 8;
    return 0;
}
