/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_00515BD0 (src/levels/39_multiplayer_menu/L39_00515BD0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

/* Always returns 0x20F, the code for an operation the library does not support. */
s32 rsa_private_key_fetch_unsupported(void) {
    return 0x20F;
}
