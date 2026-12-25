/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00133DF8 (NTSC-U func_00133DF8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x68 - 0x14];
} FrameBuffer;

typedef struct {
    u8 pad0[0x10C];
    u32 f10C;
    u32 f110;
    u32 f114;
    /* Contiguous four-word state spans offsets 0x118 through 0x127. */
    s32 f118[4];
    u8 pad128[0x134 - 0x128];
    s32 f134;
    s32 f138;
    s32 f13C;
    s32 f140;
    u8 pad144[0x14C - 0x144];
    s32 f14C;
    s32 f150;
    s32 f154;
    u8 pad158[0x184 - 0x158];
    s32 f184;
    s32 f188;
    s32 f18C;
    u8 pad190[0x198 - 0x190];
    s32 f198;
    u8 pad19C[0x1F8 - 0x19C];
    FrameBuffer fb[9];
    u8 pad5A0[0x858 - 0x5A0];
    s32 f858;
    u8 pad85C[0x87C - 0x85C];
    s32 f87C;
} MpegDecoder;

typedef struct {
    s32 w;
    s32 h;
    u8 pad8[0x40 - 8];
    MpegDecoder *q;
} MpegHeader;

extern void func_00142540();
extern u32 mpeg_alloc_aligned();

static __inline__ void var1(FrameBuffer *f, s32 w, s32 h)
{
    f->f4 = w;
    f->f8 = h;
    f->fC = w >> 4;
    f->f10 = h >> 4;
}

/* Computes the macroblock dimensions of the sequence and, when the picture size changed,
   allocates the three reference buffers and fills in the frame and field descriptors. */
void mpeg_init_frame_buffers(MpegHeader *owner)
{
    MpegDecoder *decoder;
    s32 is_mpeg2;
    s32 w;
    s32 h;
    u32 buffer_bytes;
    u32 a;
    u32 b;
    u32 c;
    s32 k;
    s32 v;

    decoder = owner->q;
    is_mpeg2 = decoder->f858;
    if (is_mpeg2 == 0) {
        decoder->f184 = 3;
        decoder->f14C = 1;
        decoder->f150 = 1;
        decoder->f198 = 1;
        decoder->f18C = 1;
        decoder->f154 = 5;
    }
    decoder->f13C = (decoder->f134 + 15) >> 4;
    if (is_mpeg2 != 0 && decoder->f14C == 0) {
        v = ((decoder->f138 + 31) >> 5) << 1;
    } else {
        v = (decoder->f138 + 15) >> 4;
    }
    decoder->f140 = v;
    h = v << 4;
    w = decoder->f13C << 4;
    if (w == owner->w && h == owner->h) {
        return;
    }
    k = 0x180;
    owner->w = w;
    owner->h = h;
    buffer_bytes = (u32)(w * (h * k)) >> 8;
    func_00142540(decoder->f118);
    decoder->f10C = mpeg_alloc_aligned(decoder, decoder->f118, buffer_bytes, 0x40);
    decoder->f110 = mpeg_alloc_aligned(decoder, decoder->f118, buffer_bytes, 0x40);
    decoder->f114 = mpeg_alloc_aligned(decoder, decoder->f118, buffer_bytes, 0x40);
    if (decoder->f87C == 0) {
        s32 n;
        a = (decoder->f10C & 0x0FFFFFFF) | 0x20000000;
        b = (decoder->f110 & 0x0FFFFFFF) | 0x20000000;
        c = (decoder->f114 & 0x0FFFFFFF) | 0x20000000;
        n = owner->w * owner->h / 512 * k;
        decoder->fb[0].f0 = a;
        decoder->fb[1].f0 = b;
        decoder->fb[2].f0 = c;
        decoder->fb[3].f0 = a;
        decoder->fb[4].f0 = b;
        decoder->fb[5].f0 = c;
        decoder->fb[6].f0 = a + n;
        decoder->fb[7].f0 = b + n;
        decoder->fb[8].f0 = c + n;
    } else if (decoder->f87C == 1) {
        s32 n;
        n = owner->w * owner->h / 512 * k;
        decoder->fb[0].f0 = decoder->f10C;
        decoder->fb[1].f0 = decoder->f110;
        decoder->fb[2].f0 = decoder->f114;
        decoder->fb[3].f0 = decoder->f10C;
        decoder->fb[4].f0 = decoder->f110;
        decoder->fb[5].f0 = decoder->f114;
        decoder->fb[6].f0 = decoder->f10C + n;
        decoder->fb[7].f0 = decoder->f110 + n;
        decoder->fb[8].f0 = decoder->f114 + n;
    }
    var1(&decoder->fb[0], w, h);
    var1(&decoder->fb[1], w, h);
    var1(&decoder->fb[2], w, h);
    var1(&decoder->fb[3], w, h / 2);
    var1(&decoder->fb[4], w, h / 2);
    var1(&decoder->fb[5], w, h / 2);
    var1(&decoder->fb[6], w, h / 2);
    var1(&decoder->fb[7], w, h / 2);
    var1(&decoder->fb[8], w, h / 2);
}
