/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004DFB88 (src/levels/39_multiplayer_menu/L39_004DF158.c, GPL-3.0), the same code in both games. */

typedef struct {
    u32 state[4];
    u32 count[2];
    u8 buf[64];
    s32 buffered;
} Md5Ctx;
typedef struct { u8 b[64]; } __attribute__((packed)) Md5Block;
extern void md5_transform();
extern void *libc_memcpy(void *, const void *, unsigned int);
/* Adds len bytes to an MD5 context: tracks the bit count, buffers partial input and transforms
   each full 64-byte block. */
void md5_context_update(Md5Ctx *ctx, u8 *data, u64 len) {
    u8 *pending = ctx->buf;
    u64 old_low;
    u64 new_low;
    s32 n;
    if (len == 0)
        return;
    old_low = ctx->count[0];
    new_low = (old_low + (len << 3)) & 0xFFFFFFFF;
    if (new_low < old_low)
        ctx->count[1]++;
    ctx->count[1] += len >> 29;
    ctx->count[0] = new_low;
    if (ctx->buffered != 0) {
                if (ctx->buffered + len < 64) {
            n = len;
            libc_memcpy(pending + ctx->buffered, data, n);
            ctx->buffered += n;
            return;
        }
        n = 64;
        n -= ctx->buffered;
        libc_memcpy(pending + ctx->buffered, data, n);
        md5_transform(ctx, pending);
        len -= n;
        data += n;
        ctx->buffered = 0;
    }
    while (len >= 64) {
        len -= 64;
        *(Md5Block *)pending = *(Md5Block *)data;
        md5_transform(ctx, pending);
        data += 64;
    }
    ctx->buffered = len;
    if (len != 0)
        libc_memcpy(pending, data, len);
}
typedef struct {
    u32 state[4];
    u32 count[2];
    u8 buf[64];
    s32 len;
} Md5Context;
extern void md5_transform(Md5Context *, u8 *);
