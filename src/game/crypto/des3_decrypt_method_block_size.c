/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004F57C8 (src/levels/39_multiplayer_menu/L39_004F57A0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

/* Stores 8 (the block size in bytes) in *out and returns 0. The first argument is unused. */
s32 des3_decrypt_method_block_size(void *arg0, s32 *out) {
    *out = 8;
    return 0;
}
