/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004DCAB0 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern void func_L00_0051EB68(void *);

/* Release the public key context of operation if allocated and
 * return zero. */
s32 func_L00_00518AD0(void *operation) {
    void *ctx = *(void **)((char *)operation + 0x1C);
    if (ctx != 0) {
        func_L00_0051EB68(ctx);
    }
    return 0;
}
