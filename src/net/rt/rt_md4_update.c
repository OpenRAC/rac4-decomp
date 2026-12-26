/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    u32 state[4];
    u32 count[2];
    u8 buf[64];
} Md5;

extern void rt_md4_transform(Md5 *, u8 *);
extern void *libc_memcpy(void *, const void *, u32);

/* Adds len bytes to the 64-byte block buffer, running the block transform on each full block. */
void rt_md4_update(Md5 *ctx, u8 *input, u32 len) {
    u32 i;
    u32 index;
    u32 partLen;

    index = (ctx->count[0] >> 3) & 0x3F;
    if ((ctx->count[0] += len << 3) < (len << 3)) {
        ctx->count[1]++;
    }
    ctx->count[1] += len >> 29;
    partLen = 64 - index;
    if (len >= partLen) {
        libc_memcpy(&ctx->buf[index], input, partLen);
        rt_md4_transform(ctx, ctx->buf);
        for (i = partLen; i + 63 < len; i += 64) {
            rt_md4_transform(ctx, &input[i]);
        }
        index = 0;
    } else {
        i = 0;
    }
    libc_memcpy(&ctx->buf[index], &input[i], len - i);
}
