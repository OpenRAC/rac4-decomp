/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 b[0x40];
} Block40;

typedef struct {
    u32 state[4];
    u32 count[2];
    u8 buf[0x40];
} Md5;

extern void libc_memcpy(void *, void *, s32);
extern void func_01EB1E90(Md5 *);

/* Feeds bytes to a 64-byte block digest: counts them, completes the pending block, processes whole blocks,
 * keeps the rest. */
void func_01EB1C60(Md5 *ctx, u8 *src, u32 len) {
    u32 idx;
    u32 part;

    idx = ctx->count[0] & 0x3F;
    ctx->count[0] += len;
    if (ctx->count[0] < len) {
        ctx->count[1]++;
    }
    part = 0x40 - idx;
    if (len >= part) {
        libc_memcpy(&ctx->buf[idx], src, part);
        idx = 0;
        func_01EB1E90(ctx);
        len -= part;
        src += part;
        while (len >= 0x40) {
            *(Block40 *)ctx->buf = *(Block40 *)src;
            func_01EB1E90(ctx);
            len -= 0x40;
            src += 0x40;
        }
    }
    libc_memcpy(&ctx->buf[idx], src, len);
}
