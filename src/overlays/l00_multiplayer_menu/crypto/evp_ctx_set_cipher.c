/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_00504A58 (src/levels/39_multiplayer_menu/L39_00504A58.c, GPL-3.0), the same code in both games. */

typedef struct {
    u8 pad[0x1C];
    s32 ctx_size;
} Type1;
typedef struct {
    Type1 *cipher;
    u8 pad4[0x74 - 0x4];
    s32 state_size;
    void *state;
    u8 pad7C[0x80 - 0x7C];
    s32 f80;
    u8 pad84[0x88 - 0x84];
    s64 f88;
} Type2;
extern void *libc_memset(void *, s32, s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc(s32);
extern void crypto_free(void *);
/* Attaches a cipher to a context, reallocating and clearing its state buffer when the size
   differs, and resets the counters. Returns 0 if allocation fails. */
s32 evp_ctx_set_cipher(Type2 *ctx, Type1 *cipher) {
    if (ctx->cipher != 0) {
        if (ctx->state != 0) {
            libc_memset(ctx->state, 0, ctx->state_size);
        }
        if (cipher == 0 || ctx->state_size != cipher->ctx_size) {
            crypto_free(ctx->state);
            ctx->state = 0;
        }
    }
    if (cipher != 0 && ctx->state == 0 && cipher->ctx_size > 0) {
        ctx->state = crypto_malloc(cipher->ctx_size);
        if (ctx->state == 0) {
            ERR_put_error(6, 0x6E, 0x21, 0, 0);
            return 0;
        }
    }
    if (cipher != 0) {
        ctx->state_size = cipher->ctx_size;
        if (cipher->ctx_size > 0) {
            libc_memset(ctx->state, 0, cipher->ctx_size);
        }
        ctx->cipher = cipher;
    }
    ctx->f80 = 0;
    ctx->f88 = 0;
    return 1;
}
