/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

// md5_update of Christophe Devine's md5.c (THIRD_PARTY_NOTICES.md): adds length bytes of input.
typedef unsigned long uint32;
typedef struct { uint32 total[2]; uint32 state[4]; u8 buffer[64]; } md5_context;
void *libc_memcpy(void *, void *, s32);
void md5_process(md5_context *, u8 *);
/* Feeds length bytes into an MD5 context, processing each full 64-byte block. */
void md5_update(md5_context *ctx, u8 *input, uint32 length) {
    uint32 left, fill;

    if (!length) {
        return;
    }
    left = (ctx->total[0] >> 3) & 0x3F;
    fill = 64 - left;
    ctx->total[0] += length << 3;
    ctx->total[1] += length >> 29;
    ctx->total[0] &= 0xFFFFFFFF;
    ctx->total[1] += ctx->total[0] < (length << 3);
    if (left && length >= fill) {
        libc_memcpy((void *)(ctx->buffer + left), (void *)input, fill);
        md5_process(ctx, ctx->buffer);
        length -= fill;
        input += fill;
        left = 0;
    }
    while (length >= 64) {
        md5_process(ctx, input);
        length -= 64;
        input += 64;
    }
    if (length) {
        libc_memcpy((void *)(ctx->buffer + left), (void *)input, length);
    }
}
