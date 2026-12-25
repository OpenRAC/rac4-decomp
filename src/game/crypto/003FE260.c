/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004F5588 (src/levels/39_multiplayer_menu/L39_004F5588.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern s32 func_003FE278();

/* Stores the address of func_003FE278 (the key buffers free function) at +8 of p. Returns 0. */
s32 func_003FE260(u8 *p) {
    *(void **)(p + 8) = func_003FE278;
    return 0;
}
