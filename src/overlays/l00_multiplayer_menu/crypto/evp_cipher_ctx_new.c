/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004DE550). */
extern s32 evp_cipher_ctx_reset(void *);
extern void crypto_free(void *);
extern void *crypto_malloc(s32);

/* Allocates a 0x90-byte cipher context and resets it. Returns null and records an error on
   failure. */
void *evp_cipher_ctx_new(void) {
    void *memory = crypto_malloc(0x90);
    s32 *ctx = memory;
    if (ctx != 0) {
        ctx[0] = 0; ctx[0x78 / 4] = 0; ctx[0x74 / 4] = 0; ctx[0x7C / 4] = 0; ctx[0x80 / 4] = 0; *(s64 *)&ctx[0x88 / 4] = 0;
        if (evp_cipher_ctx_reset(ctx) != 0) return ctx;
    }
    if (memory != 0) crypto_free(memory);
    ERR_put_error(6, 0x6D, 0x21, 0, 0);
    return 0;
}
