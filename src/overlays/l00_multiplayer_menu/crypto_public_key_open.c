/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004DCA78 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern void *crypto_method_ctx_new(void);

/* Allocate the public key context for operation. Return zero or the
 * allocation error. */
s32 crypto_public_key_open(void *operation) {
    void *ctx = crypto_method_ctx_new();
    *(void **)((char *)operation + 0x1C) = ctx;
    if (ctx == 0) {
        return 0x2715;
    }
    return 0;
}
