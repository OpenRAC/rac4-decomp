/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004DCAB0 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern void crypto_method_ctx_free(void *);

/* Release the public key context of operation if allocated and
 * return zero. */
s32 crypto_public_key_close(void *operation) {
    void *ctx = *(void **)((char *)operation + 0x1C);
    if (ctx != 0) {
        crypto_method_ctx_free(ctx);
    }
    return 0;
}
