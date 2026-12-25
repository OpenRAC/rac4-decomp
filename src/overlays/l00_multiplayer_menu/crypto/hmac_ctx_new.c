/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_memset(void *, s32, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc(s32);
extern s32 evp_md_ctx_new(void);
extern void func_L00_0051A7B8(s32);

/* Allocates an HMAC context with its three digest contexts. Returns null on failure. */
void *hmac_ctx_new(void) {
    s32 *ctx = crypto_malloc(0x58);
    s32 md_ctx;
    if (ctx == 0) return 0;
    libc_memset(ctx, 0, 0x58);
    md_ctx = evp_md_ctx_new();
    ctx[1] = md_ctx;
    if (md_ctx == 0) goto failure;
    md_ctx = evp_md_ctx_new();
    ctx[2] = md_ctx;
    if (md_ctx == 0) goto failure;
    md_ctx = evp_md_ctx_new();
    ctx[3] = md_ctx;
    if (md_ctx == 0) goto failure;
    return ctx;
failure:
    if (ctx[1] != 0) func_L00_0051A7B8(ctx[1]);
    if (ctx[2] != 0) func_L00_0051A7B8(ctx[2]);
    if (ctx[3] != 0) func_L00_0051A7B8(ctx[3]);
    ERR_put_error(0x18, 0x64, 0x21, 0, 0);
    return 0;
}
