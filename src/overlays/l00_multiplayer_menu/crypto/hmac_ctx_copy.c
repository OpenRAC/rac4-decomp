/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"

typedef struct { u8 b[64]; } Blob64;

typedef struct {
    s32 md;
    s32 md_ctx;
    s32 i_ctx;
    s32 o_ctx;
    s32 block_size;
    s32 key_length;
    Blob64 key;
} HmacCtx;

s32 EVP_MD_CTX_copy(s32, s32);

/* Copies an HMAC context, including its three digest contexts and key block. Returns 1 on
   success. */
s32 hmac_ctx_copy(HmacCtx *dst, HmacCtx *src) {
    dst->md = src->md;
    if (EVP_MD_CTX_copy(dst->md_ctx, src->md_ctx) == 0) {
        return 0;
    }
    if (EVP_MD_CTX_copy(dst->i_ctx, src->i_ctx) == 0) {
        return 0;
    }
    if (EVP_MD_CTX_copy(dst->o_ctx, src->o_ctx) == 0) {
        return 0;
    }
    dst->block_size = src->block_size;
    dst->key_length = src->key_length;
    dst->key = src->key;
    return 1;
}
