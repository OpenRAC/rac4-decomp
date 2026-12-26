/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004F5670 (src/levels/39_multiplayer_menu/L39_004F5670.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

/* Stores 0x80 (the size of one DES key schedule) in *out and returns 0. */
s32 des_encrypt_context_size(s32 *size_out) {
    *size_out = 0x80;
    return 0;
}
