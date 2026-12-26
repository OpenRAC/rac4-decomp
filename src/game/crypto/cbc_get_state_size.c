/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004F5040 (src/levels/39_multiplayer_menu/L39_004F4FD8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

/* Stores 0x10 in *out and returns 0. A method that reports a fixed size (16). */
s32 cbc_get_state_size(s32 *size_out) {
    *size_out = 0x10;
    return 0;
}
