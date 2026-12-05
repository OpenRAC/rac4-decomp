/* cflags: @ee29 -O2 -G0 */
#include "menu_block_buffer.h"

extern void *func_0011A518(void *dest, s32 value, u32 size);

void func_L00_0051B9D0(MenuBlockBuffer *ctx) {
    ctx->pending = 0;
    func_0011A518(ctx->state, 0, sizeof(ctx->state));
    func_0011A518(ctx->checksum, 0, sizeof(ctx->checksum));
    func_0011A518(ctx->partial, 0, sizeof(ctx->partial));
}

extern void *func_0011A370(void *dst, const void *src, u32 size);
extern void func_L00_0051BB20(MenuBlockBuffer *ctx, u8 *block);

void func_L00_0051BA20(MenuBlockBuffer *ctx, u8 *src, u64 len) {
    u8 *block;

    if (len == 0) {
        return;
    }
    block = ctx->partial;
    if (ctx->pending != 0) {
        if (ctx->pending + len < 0x10) {
            s32 n = (s32)len;

            func_0011A370(block + ctx->pending, src, n);
            ctx->pending += n;
            return;
        }
        func_0011A370(block + ctx->pending, src, 0x10 - ctx->pending);
        func_L00_0051BB20(ctx, block);
        {
            s32 n = ctx->pending;

            ctx->pending = 0;
            src += 0x10 - n;
            len -= 0x10 - n;
        }
    }
    while (len >= 0x10) {
        func_L00_0051BB20(ctx, src);
        len -= 0x10;
        src += 0x10;
    }
    {
        s32 n = (s32)len;

        func_0011A370(block, src, n);
        ctx->pending = n;
    }
}
