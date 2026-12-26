/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void func_004FAD28(void *);
extern void libc_memset(void *, s32, s32);
typedef struct DigestContext {
    s32 method;
    s32 f4;
    s32 len;
    void *buf;
} DigestContext;

/* Wipe the private digest buffer if allocated and free it and ctx. */
void evp_md_ctx_free(DigestContext *ctx) {
    if (ctx->buf != 0) {
        libc_memset(ctx->buf, 0, ctx->len);
        func_004FAD28(ctx->buf);
    }
    func_004FAD28(ctx);
}
