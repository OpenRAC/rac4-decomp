/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u32 state[4]; u32 count[2]; u8 buf[64]; } Md4State;
extern void rt_md4_encode(u8 *, u32 *, u32);
extern void func_01EB10E0(Md4State *, u8 *, u32);
extern u8 rt_md4_padding[];
extern void *libc_memset(void *, s32, s32);
/* Finishes an MD4 digest: pads to 56 bytes, appends the bit count, writes the state to digest
   and clears the context. */
void rt_md4_final(Md4State *ctx, u8 *digest) {
    u8 bits[8];
    u32 index;
    u32 pad;
    rt_md4_encode(bits, ctx->count, 8);
    index = (ctx->count[0] >> 3) & 0x3F;
    pad = (index < 56) ? (56 - index) : (120 - index);
    func_01EB10E0(ctx, rt_md4_padding, pad);
    func_01EB10E0(ctx, bits, 8);
    rt_md4_encode(digest, ctx->state, 16);
    libc_memset(ctx, 0, sizeof(*ctx));
}
