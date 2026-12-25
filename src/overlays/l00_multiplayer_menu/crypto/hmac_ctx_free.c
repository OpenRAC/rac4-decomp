/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

s32 libc_memset(void *, s32, s32);
void func_004FAD28(void *);
void func_L00_0051A7B8(s32);

/* Frees the three digest contexts, wipes the HMAC context and frees it. */
void hmac_ctx_free(u8 *ctx) {
    s32 md_ctx = *(s32 *)(ctx + 4);
    if (md_ctx != 0) func_L00_0051A7B8(md_ctx);
    md_ctx = *(s32 *)(ctx + 8);
    if (md_ctx != 0) func_L00_0051A7B8(md_ctx);
    md_ctx = *(s32 *)(ctx + 0xC);
    if (md_ctx != 0) func_L00_0051A7B8(md_ctx);
    libc_memset(ctx, 0, 0x58);
    return func_004FAD28(ctx);
}
