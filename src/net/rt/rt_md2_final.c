/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u8 b[16]; } Md2Digest;
typedef struct { Md2Digest state; u8 cksum[16]; u8 buf[16]; u32 count; } Md2;
extern void rt_md2_update(Md2 *, u8 *, u32);
extern u8 *rt_md2_padding[];
extern void *libc_memset(void *, s32, s32);
/* Finishes an MD2 digest: adds the padding and checksum blocks, copies the state to out and
   clears the context. */
void *rt_md2_final(Md2 *ctx, Md2Digest *out) {
    u32 pad = 16 - ctx->count;
    rt_md2_update(ctx, rt_md2_padding[pad], pad);
    rt_md2_update(ctx, ctx->cksum, 16);
    *out = ctx->state;
    return libc_memset(ctx, 0, sizeof(*ctx));
}
