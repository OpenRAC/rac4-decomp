/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x38];
    s32 state_size;
} DigestMethod;
typedef struct {
    DigestMethod *digest;
    s32 pad4;
    s32 state_size;
    void *state;
} DigestContext;
extern void libc_memset(void *, s32, s32);
extern void func_004FAD28(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc(s32);
/* Sets the digest of a digest context, resizing and clearing its state buffer. Returns 1, or 0
   on allocation failure. */
s32 evp_md_ctx_set_digest(DigestContext *ctx, DigestMethod *digest) {
    s32 temp_a2;
    void *temp_v0;

    if (ctx->digest != NULL) {
        libc_memset(ctx->state, 0, ctx->state_size);
        if (ctx->state_size != digest->state_size) {
            func_004FAD28(ctx->state);
            ctx->state = NULL;
            ctx->state_size = 0;
        }
    }
    if (digest != NULL) {
        if (ctx->state == NULL) {
            temp_v0 = crypto_malloc(digest->state_size);
            ctx->state = temp_v0;
            if (temp_v0 == NULL) {
                ERR_put_error(6, 0x76, 0x21, 0, 0);
                return 0;
            }
        }
    }
    ctx->digest = digest;
    if (digest != NULL) {
        ctx->state_size = digest->state_size;
    }
    temp_a2 = ctx->state_size;
    if (temp_a2 > 0) {
        libc_memset(ctx->state, 0, temp_a2);
    }
    return 1;
}
