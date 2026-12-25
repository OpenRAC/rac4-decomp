/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004EF078 (src/levels/39_multiplayer_menu/L39_004ECE38.c, GPL-3.0), the same code in both games. */

extern s32 func_L00_0051A6E0(s32);
extern void *hmac_ctx_new(void);
extern void hmac_ctx_free(void *);
extern s32 hmac_ctx_copy(void *, void *);
extern s32 hmac_init(void *, u8 *, s32, s32);
extern void func_L00_0051B208(void *, void *, s32);
extern s32 hmac_final(void *, u8 *, s32 *);
extern void libc_memcpy(void *, void *, s32);
extern void libc_memset(void *, s32, s32);
/* Expands a secret and seed into olen bytes with the TLS 1.0 P_hash chain of HMACs. Returns 1 on
   success. */
s32 tls1_p_hash(s32 digest, u8 *secret, s32 secret_length, s32 seed, s32 seed_len, u8 *output, s32 output_length) {
    s32 digest_size;
    s32 written;
    void *ctx;
    void *ctx_a;
    u8 chain[0x40];
    s32 chain_length;
    s32 ret = 0;
    digest_size = func_L00_0051A6E0(digest);
    ctx = hmac_ctx_new();
    ctx_a = hmac_ctx_new();
    if (ctx == 0 || ctx_a == 0) {
        goto err;
    }
    if (!hmac_init(ctx, secret, secret_length, digest)) {
        goto err;
    }
    func_L00_0051B208(ctx, (void *)seed, seed_len);
    if (!hmac_final(ctx, chain, &chain_length)) {
        goto err;
    }
    for (;;) {
        if (!hmac_init(ctx, 0, 0, 0)) {
            goto err;
        }
        func_L00_0051B208(ctx, chain, chain_length);
        if (!hmac_ctx_copy(ctx_a, ctx)) {
            goto err;
        }
        func_L00_0051B208(ctx, (void *)seed, seed_len);
        if (output_length > digest_size) {
            if (!hmac_final(ctx, output, &written)) {
                goto err;
            }
            output += written;
            output_length -= written;
            if (!hmac_final(ctx_a, chain, &chain_length)) {
                goto err;
            }
        } else {
            if (!hmac_final(ctx, chain, &chain_length)) {
                goto err;
            }
            libc_memcpy(output, chain, output_length);
            break;
        }
    }
    ret = 1;
err:
    if (ctx != 0) {
        hmac_ctx_free(ctx);
    }
    if (ctx_a != 0) {
        hmac_ctx_free(ctx_a);
    }
    libc_memset(chain, 0, 0x40);
    return ret;
}
extern s32 tls1_p_hash(s32, u8 *, s32, s32, s32, u8 *, s32);
