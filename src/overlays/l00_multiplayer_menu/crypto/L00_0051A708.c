/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004DE908 (src/levels/39_multiplayer_menu/L39_004DE908.c, GPL-3.0), the same code in both games. */
#include "common.h"

/* Return the block size in bytes for the cipher bound to ctx. */
s32 func_L00_0051A708(s32 **ctx) {
    return (*ctx)[1];
}
