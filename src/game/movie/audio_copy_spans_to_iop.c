/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"

extern s32 iop_dma_send(s32, s32, s32, s32);
s32 audio_copy_spans_to_iop(s32 ctx, s32 dest0, s32 dest0_size, s32 dest1, s32 dest1_size, s32 src0, s32 src0_size, s32 src1, s32 src1_size) STACK_ARGS;

/* Copies two source spans (r of b bytes and s of c bytes) into two destination spans (p of a
   bytes and q of d bytes), trimming the sources when they do not fit. Returns the number of
   bytes copied. */
s32 audio_copy_spans_to_iop(s32 ctx, s32 dest0, s32 dest0_size, s32 dest1, s32 dest1_size, s32 src0, s32 src0_size, s32 src1, s32 src1_size) {
    s32 excess;
    s32 room_left;
    if (dest0_size + dest1_size < src0_size + src1_size) {
        excess = src0_size + src1_size - (dest0_size + dest1_size);
        if (src1_size <= excess) {
            src0_size -= excess - src1_size;
            src1_size = 0;
        } else {
            src1_size -= excess;
        }
    }
    if (dest0_size <= src0_size) {
        iop_dma_send(ctx, dest0, src0, dest0_size);
        iop_dma_send(ctx, dest1, src0 + dest0_size, src0_size - dest0_size);
        iop_dma_send(ctx, dest1 + src0_size - dest0_size, src1, src1_size);
    } else if ((room_left = dest0_size - src0_size) <= src1_size) {
        iop_dma_send(ctx, dest0, src0, src0_size);
        iop_dma_send(ctx, dest0 + src0_size, src1, room_left);
        iop_dma_send(ctx, dest1, src1 + dest0_size - src0_size, src1_size - room_left);
    } else {
        iop_dma_send(ctx, dest0, src0, src0_size);
        iop_dma_send(ctx, dest0 + src0_size, src1, src1_size);
    }
    return src0_size + src1_size;
}
