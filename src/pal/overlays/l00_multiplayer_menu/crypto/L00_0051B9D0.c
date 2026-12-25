/* cflags: @ee29 -O2 -G0 */
#include "menu_block_buffer.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern void *libc_memset(void *dest, s32 value, u32 size);

void func_L00_0051B9D0(MenuBlockBuffer *ctx) {
    ctx->pending = 0;
    libc_memset(ctx->state, 0, sizeof(ctx->state));
    libc_memset(ctx->checksum, 0, sizeof(ctx->checksum));
    libc_memset(ctx->partial, 0, sizeof(ctx->partial));
}

extern void *libc_memcpy(void *dst, const void *src, u32 size);
extern void md2_block(MenuBlockBuffer *ctx, u8 *block);

void func_L00_0051BA20(MenuBlockBuffer *ctx, u8 *src, u64 len) {
    u8 *block;

    if (len == 0) {
        return;
    }
    block = ctx->partial;
    if (ctx->pending != 0) {
        if (ctx->pending + len < 0x10) {
            s32 n = (s32)len;

            libc_memcpy(block + ctx->pending, src, n);
            ctx->pending += n;
            return;
        }
        libc_memcpy(block + ctx->pending, src, 0x10 - ctx->pending);
        md2_block(ctx, block);
        {
            s32 n = ctx->pending;

            ctx->pending = 0;
            src += 0x10 - n;
            len -= 0x10 - n;
        }
    }
    while (len >= 0x10) {
        md2_block(ctx, src);
        len -= 0x10;
        src += 0x10;
    }
    {
        s32 n = (s32)len;

        libc_memcpy(block, src, n);
        ctx->pending = n;
    }
}
