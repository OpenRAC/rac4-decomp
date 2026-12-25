/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004E00C8 (src/levels/39_multiplayer_menu/L39_004DF158.c, GPL-3.0), the same code in both games. */

extern void md5_transform();
typedef struct {
    u32 state[4];
    u32 count[2];
    u8 buf[64];
    s32 buffered;
} Md5Ctx;
extern void md5_transform(Md5Ctx *, u8 *);
extern void libc_memset(void *, s32, s32);
/* Pads the message with the bit count, runs the last transforms and writes the 16-byte digest. */
void md5_final(u8 *digest, Md5Ctx *ctx) {
    u8 *buf = ctx->buf;
    s32 n = ctx->buffered;
    u32 word;
    buf[n++] = 0x80;
    if (ctx->buffered >= 0x38) {
        while (n < 64)
            buf[n++] = 0;
        md5_transform(ctx, buf);
        n = 0;
    }
    libc_memset(buf + n, 0, 0x38 - n);
    word = ctx->count[0];
    buf[0x38] = word;
    buf[0x39] = word >> 8;
    buf[0x3A] = word >> 16;
    buf[0x3B] = word >> 24;
    word = ctx->count[1];
    buf[0x3C] = word;
    buf[0x3D] = word >> 8;
    buf[0x3E] = word >> 16;
    buf[0x3F] = word >> 24;
    md5_transform(ctx, buf);
    buf = digest;
    word = ctx->state[0];
    *buf++ = word;
    *buf++ = word >> 8;
    *buf++ = word >> 16;
    *buf++ = word >> 24;
    word = ctx->state[1];
    *buf++ = word;
    *buf++ = word >> 8;
    *buf++ = word >> 16;
    *buf++ = word >> 24;
    word = ctx->state[2];
    *buf++ = word;
    *buf++ = word >> 8;
    *buf++ = word >> 16;
    *buf++ = word >> 24;
    word = ctx->state[3];
    *buf++ = word;
    *buf++ = word >> 8;
    *buf++ = word >> 16;
    *buf++ = word >> 24;
    ctx->buffered = 0;
}
