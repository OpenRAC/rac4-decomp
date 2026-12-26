/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004DF6D0 (src/levels/39_multiplayer_menu/L39_004DF158.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct Md2InitView {
    s32 num;
    u8 data[16];
    u32 cksm[16];
    u32 state[16];
} Md2InitView;

extern void *libc_memset(void *, s32, s32);

/* Clear the MD2 state, checksum and partial block in ctx. */
void md2_init(Md2InitView *ctx) {
    ctx->num = 0;
    libc_memset(ctx->state, 0, 0x40);
    libc_memset(ctx->cksm, 0, 0x40);
    libc_memset(ctx->data, 0, 0x10);
}
