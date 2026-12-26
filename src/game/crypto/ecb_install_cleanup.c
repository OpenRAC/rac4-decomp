/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_004F5588 (src/levels/39_multiplayer_menu/L39_004F5588.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

extern s32 ecb_buffer_free();

/* Stores the address of `ecb_buffer_free` (the key buffers free function) at +8 of p. Returns 0. */
s32 ecb_install_cleanup(u8 *p) {
    *(void **)(p + 8) = ecb_buffer_free;
    return 0;
}
