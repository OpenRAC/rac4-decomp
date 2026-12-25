/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004F57D8 (src/levels/39_multiplayer_menu/L39_004F57A0.c, GPL-3.0), the same code in both games. */
#include "common.h"

/* Stores 0x180 (three DES key schedules) in *out and returns 0. */
s32 func_003FDD60(s32 *out) {
    *out = 0x180;
    return 0;
}
