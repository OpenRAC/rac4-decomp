/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004DE908 (src/levels/39_multiplayer_menu/L39_004DE908.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

/* Return the block size in bytes for the cipher bound to ctx. */
s32 evp_cipher_ctx_block_size(s32 **ctx) {
    return (*ctx)[1];
}
