/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004DBE68 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/core.h"

extern void *libc_memset(void *, s32, s32);

/* Fill out with 128 zero bytes and set length. Return zero or a buffer
 * error. */
s32 func_L00_00517ED0(void *unused, void *out, s32 *length) {
    if (libc_memset(out, 0, 0x80) == 0) {
        return 0x2711;
    }
    *length = 0x80;
    return 0;
}
