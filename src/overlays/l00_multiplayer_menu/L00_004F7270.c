/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004BB470 (src/levels/39_multiplayer_menu/L39_004BB3F0.c, GPL-3.0), the same code in both games. */
#include "common.h"

/* Return the special retry bit of bio for SSL error classification. */
s32 func_L00_004F7270(void *bio) {
    return (*(s32 *)((u8 *)bio + 0x14)) & 4;
}
