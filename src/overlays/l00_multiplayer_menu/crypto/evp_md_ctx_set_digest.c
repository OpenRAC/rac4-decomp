/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x38];
    s32 unk38;
} Type1;
typedef struct {
    Type1 *unk0;
    s32 pad4;
    s32 unk8;
    void *unkC;
} Type0;
extern void libc_memset(void *, s32, s32);
extern void func_004FAD28(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc(s32);
/* Sets the digest of a digest context, resizing and clearing its state buffer. Returns 1, or 0
   on allocation failure. */
s32 evp_md_ctx_set_digest(Type0 *ctx, Type1 *digest) {
    s32 temp_a2;
    void *temp_v0;

    if (ctx->unk0 != NULL) {
        libc_memset(ctx->unkC, 0, ctx->unk8);
        if (ctx->unk8 != digest->unk38) {
            func_004FAD28(ctx->unkC);
            ctx->unkC = NULL;
            ctx->unk8 = 0;
        }
    }
    if (digest != NULL) {
        if (ctx->unkC == NULL) {
            temp_v0 = crypto_malloc(digest->unk38);
            ctx->unkC = temp_v0;
            if (temp_v0 == NULL) {
                ERR_put_error(6, 0x76, 0x21, 0, 0);
                return 0;
            }
        }
    }
    ctx->unk0 = digest;
    if (digest != NULL) {
        ctx->unk8 = digest->unk38;
    }
    temp_a2 = ctx->unk8;
    if (temp_a2 > 0) {
        libc_memset(ctx->unkC, 0, temp_a2);
    }
    return 1;
}
