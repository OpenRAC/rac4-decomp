/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00135F08 (NTSC-U func_00135F08, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad[0x28];
    s32 x28;
} FrameBuffer;

typedef struct {
    u8 pad[0x130];
    s32 x130;
    u8 pad134[0x50];
    s32 x184;
    u8 pad188[0x48];
    FrameBuffer *x1D0;
    u8 pad1D4[0xC];
    FrameBuffer *x1E0;
    u8 pad1E4[0xC];
    FrameBuffer *x1F0;
} MpegDecoder;

extern char D_00195648[];
extern char D_00195668[];
extern s32 mpeg_error();
extern s32 mpeg_decode_picture_slices(MpegDecoder *);

/* Decodes the slices of the current picture into the buffer for its picture structure and marks
   that buffer valid on success. */
s32 mpeg_dec_picture(MpegDecoder *decoder) {
    FrameBuffer *buffer;
    s32 ok;

    if (decoder->x184 == 3 && decoder->x130 != 0) {
        mpeg_error(decoder, D_00195648);
        decoder->x130 = 0;
    }
    switch (decoder->x184) {
    case 3:
        buffer = decoder->x1D0;
        break;
    case 1:
        buffer = decoder->x1E0;
        break;
    case 2:
        buffer = decoder->x1F0;
        break;
    default:
        buffer = decoder->x1D0;
        mpeg_error(decoder, D_00195668);
        break;
    }
    ok = mpeg_decode_picture_slices(decoder);
    if (ok != 0) {
        buffer->x28 = 1;
    }
    return ok;
}
