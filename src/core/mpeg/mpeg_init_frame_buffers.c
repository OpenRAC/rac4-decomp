/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00133DF8 (NTSC-U func_00133DF8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 data;
    s32 width;
    s32 height;
    s32 mb_width;
    s32 mb_height;
    u8 pad14[0x68 - 0x14];
} FrameBuffer;

typedef struct {
    u8 pad0[0x10C];
    u32 first_frame_memory;
    u32 second_frame_memory;
    u32 third_frame_memory;
    /* Contiguous four-word state spans offsets 0x118 through 0x127. */
    s32 arena[4];
    u8 pad128[0x134 - 0x128];
    s32 horizontal_size;
    s32 vertical_size;
    s32 mb_width;
    s32 mb_height;
    u8 pad144[0x14C - 0x144];
    s32 progressive_sequence;
    s32 chroma_format;
    s32 matrix_coefficients;
    u8 pad158[0x184 - 0x158];
    s32 picture_structure;
    s32 top_field_first;
    s32 frame_pred_frame_dct;
    u8 pad190[0x198 - 0x190];
    s32 progressive_frame;
    u8 pad19C[0x1F8 - 0x19C];
    FrameBuffer fb[9];
    u8 pad5A0[0x858 - 0x5A0];
    s32 is_mpeg2;
    u8 pad85C[0x87C - 0x85C];
    s32 f87C;
} MpegDecoder;

typedef struct {
    s32 w;
    s32 h;
    u8 pad8[0x40 - 8];
    MpegDecoder *q;
} MpegHeader;

extern void mpeg_arena_rewind();
extern u32 mpeg_alloc_aligned();

static __inline__ void var1(FrameBuffer *f, s32 w, s32 h)
{
    f->width = w;
    f->height = h;
    f->mb_width = w >> 4;
    f->mb_height = h >> 4;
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
    is_mpeg2 = decoder->is_mpeg2;
    if (is_mpeg2 == 0) {
        decoder->picture_structure = 3;
        decoder->progressive_sequence = 1;
        decoder->chroma_format = 1;
        decoder->progressive_frame = 1;
        decoder->frame_pred_frame_dct = 1;
        decoder->matrix_coefficients = 5;
    }
    decoder->mb_width = (decoder->horizontal_size + 15) >> 4;
    if (is_mpeg2 != 0 && decoder->progressive_sequence == 0) {
        v = ((decoder->vertical_size + 31) >> 5) << 1;
    } else {
        v = (decoder->vertical_size + 15) >> 4;
    }
    decoder->mb_height = v;
    h = v << 4;
    w = decoder->mb_width << 4;
    if (w == owner->w && h == owner->h) {
        return;
    }
    k = 0x180;
    owner->w = w;
    owner->h = h;
    buffer_bytes = (u32)(w * (h * k)) >> 8;
    mpeg_arena_rewind(decoder->arena);
    decoder->first_frame_memory = mpeg_alloc_aligned(decoder, decoder->arena, buffer_bytes, 0x40);
    decoder->second_frame_memory = mpeg_alloc_aligned(decoder, decoder->arena, buffer_bytes, 0x40);
    decoder->third_frame_memory = mpeg_alloc_aligned(decoder, decoder->arena, buffer_bytes, 0x40);
    if (decoder->f87C == 0) {
        s32 n;
        a = (decoder->first_frame_memory & 0x0FFFFFFF) | 0x20000000;
        b = (decoder->second_frame_memory & 0x0FFFFFFF) | 0x20000000;
        c = (decoder->third_frame_memory & 0x0FFFFFFF) | 0x20000000;
        n = owner->w * owner->h / 512 * k;
        decoder->fb[0].data = a;
        decoder->fb[1].data = b;
        decoder->fb[2].data = c;
        decoder->fb[3].data = a;
        decoder->fb[4].data = b;
        decoder->fb[5].data = c;
        decoder->fb[6].data = a + n;
        decoder->fb[7].data = b + n;
        decoder->fb[8].data = c + n;
    } else if (decoder->f87C == 1) {
        s32 n;
        n = owner->w * owner->h / 512 * k;
        decoder->fb[0].data = decoder->first_frame_memory;
        decoder->fb[1].data = decoder->second_frame_memory;
        decoder->fb[2].data = decoder->third_frame_memory;
        decoder->fb[3].data = decoder->first_frame_memory;
        decoder->fb[4].data = decoder->second_frame_memory;
        decoder->fb[5].data = decoder->third_frame_memory;
        decoder->fb[6].data = decoder->first_frame_memory + n;
        decoder->fb[7].data = decoder->second_frame_memory + n;
        decoder->fb[8].data = decoder->third_frame_memory + n;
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
