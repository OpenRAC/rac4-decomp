/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00137620 (NTSC-U func_00137620, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u64 buf;
    u64 pos;
    u32 x10;
    u8 *ptr;
    s32 f18;
    u8 *f1C;
    u8 *end;
} MpegBitReader;

typedef struct {
    u32 ext;
    u32 scr;
    u32 f8;
    u32 sys;
} MpegPackHeader;

extern void mpeg_skip_system_header(MpegBitReader *, MpegPackHeader *);

static __inline__ void var1(MpegBitReader *bs, s32 n) {
    bs->buf <<= n;
    bs->f18 -= n;
    while (bs->f18 <= 56) {
        bs->buf |= (u64)*bs->ptr++ << (56 - bs->f18);
        if (bs->ptr >= bs->end) bs->ptr = bs->f1C;
        bs->f18 += 8;
    }
    bs->pos += n;
}

static __inline__ u32 var2(MpegBitReader *bs, s32 n) {
    u32 v = bs->buf >> (64 - n);
    var1(bs, n);
    return v;
}

/* Parses a program stream pack header: reads the system clock reference and stuffing, and skips
   a following system header. Returns 1. */
s32 mpeg_parse_pack_header(MpegBitReader *stream, MpegPackHeader *header) {
    u32 a, b, c, n, i;

    var1(stream, 34);
    a = var2(stream, 3);
    var1(stream, 1);
    b = var2(stream, 15);
    var1(stream, 1);
    c = var2(stream, 15);
    var1(stream, 1);
    header->ext = var2(stream, 9);
    var1(stream, 30);
    n = var2(stream, 3);
    header->scr = (a << 30) | (b << 15) | c;
    header->f8 = a >> 2;
    for (i = 0; i < n; i++) {
        var1(stream, 8);
    }
    if ((s32)(stream->buf >> 32) == 0x1BB) {
        header->sys = 1;
        mpeg_skip_system_header(stream, header);
    } else {
        header->sys = 0;
    }
    return 1;
}
