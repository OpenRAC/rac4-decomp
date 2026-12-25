/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004DBEB0 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/core.h"

extern void *libc_memset(void *, s32, s32);

/* Ignore the input and supply 256 zero bytes in out with length. Return
 * zero or a buffer error. */
s32 func_L00_00517F18(void *unused, void *input, void *input_len, void *out, s32 *length) {
    if (libc_memset(out, 0, 0x100) == 0) {
        return 0x2711;
    }
    *length = 0x100;
    return 0;
}
