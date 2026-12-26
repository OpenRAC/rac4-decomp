/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00137450 (NTSC-U func_00137450, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

/* libmpeg: skip a PS system header (then its stream entries); 2.9-ee-991111 */
typedef struct {
    u64 buf;
    u64 pos;
    u32 x10;
    u8 *ptr;
    s32 bits_in_buffer;
    u8 *ring_start;
    u8 *end;
} MpegBitReader;

static __inline__ void var1(MpegBitReader *bs, s32 n) {
    bs->buf <<= n;
    bs->bits_in_buffer -= n;
    while (bs->bits_in_buffer <= 56) {
        bs->buf |= (u64)*bs->ptr++ << (56 - bs->bits_in_buffer);
        if (bs->ptr >= bs->end) bs->ptr = bs->ring_start;
        bs->bits_in_buffer += 8;
    }
    bs->pos += n;
}

static __inline__ u32 var2(MpegBitReader *bs, s32 n) {
    return bs->buf >> (64 - n);
}

/* Skips a program stream system header and its per-stream entries. Returns 1. */
s32 mpeg_skip_system_header(MpegBitReader *stream) {
    var1(stream, 56);
    var1(stream, 40);
    while (var2(stream, 1) == 1) {
        var1(stream, 24);
    }
    return 1;
}
