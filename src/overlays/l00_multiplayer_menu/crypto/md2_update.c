/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004DF720 (src/levels/39_multiplayer_menu/L39_004DF158.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* OpenSSL MD2_Update (md2_dgst.c) */
typedef struct {
    s32 num;
    u8 data[16];
    u32 cksm[16];
    u32 state[16];
} Md2Context;

extern void *libc_memcpy(void *, const void *, unsigned int);
extern void md2_block(void *, u8 *);

/* Feed len bytes of data to ctx in 16-byte blocks and buffer any tail. */
void md2_update(Md2Context *ctx, u8 *data, u64 len) {
    u8 *block;

    if (len == 0)
        return;

    block = ctx->data;
    if (ctx->num != 0) {
        if ((ctx->num + len) >= 16) {
            libc_memcpy(&block[ctx->num], data, 16 - ctx->num);
            md2_block(ctx, ctx->data);
            data += 16 - ctx->num;
            len -= 16 - ctx->num;
            ctx->num = 0;
        } else {
            libc_memcpy(&block[ctx->num], data, (s32)len);
            ctx->num += (s32)len;
            return;
        }
    }
    while (len >= 16) {
        md2_block(ctx, data);
        data += 16;
        len -= 16;
    }
    libc_memcpy(block, data, (s32)len);
    ctx->num = (s32)len;
}
