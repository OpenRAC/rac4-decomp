/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct HmacCtx HmacCtx;
struct HmacCtx {
    s32 md;
    s32 md_ctx;
    s32 i_ctx;
    s32 o_ctx;
    s32 f10;
    s32 key_length;
    u8 key[0x40];
};

void libc_memcpy(void *, void *, s32);
void libc_memset(void *, s32, s32);
s32 func_00540E58(s32);
s32 func_L00_00519490(s32, s32);
void evp_digest_update(s32, void *, s32);
void evp_digest_final(s32, void *, void *);
s32 EVP_MD_CTX_copy(s32, s32);

/* Sets the key and digest of an HMAC context (either may be null to keep the old one) and primes
   the inner and outer digests with the padded key. */
s32 hmac_init(HmacCtx *ctx, void *key, s32 key_len, s32 md) {
    u8 pad[0x40];
    s32 i;
    s32 reset;

    reset = 0;
    if (md != 0) {
        reset = 1;
        ctx->md = md;
    } else {
        md = ctx->md;
    }
    if (key != 0) {
        reset = 1;
        if (func_00540E58(md) < key_len) {
            if (func_L00_00519490(ctx->md_ctx, md) == 0) {
                return 0;
            }
            evp_digest_update(ctx->md_ctx, key, key_len);
            evp_digest_final(ctx->md_ctx, ctx->key, &ctx->key_length);
        } else {
            libc_memcpy(ctx->key, key, key_len);
            {
            s32 n = 0x40 - key_len;
            libc_memset(ctx->key + key_len, 0, n);
            }
            ctx->key_length = key_len;
        }
    }
    if (reset != 0) {
        for (i = 0; i < 0x40; i++) {
            pad[i] = ctx->key[i] ^ 0x36;
        }
        if (func_L00_00519490(ctx->i_ctx, md) == 0) {
            return 0;
        }
        evp_digest_update(ctx->i_ctx, pad, func_00540E58(md));
        for (i = 0; i < 0x40; i++) {
            pad[i] = ctx->key[i] ^ 0x5C;
        }
        func_L00_00519490(ctx->o_ctx, md);
        evp_digest_update(ctx->o_ctx, pad, func_00540E58(md));
    }
    return EVP_MD_CTX_copy(ctx->md_ctx, ctx->i_ctx) != 0;
}
