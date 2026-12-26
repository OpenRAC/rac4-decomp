/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00135F08 (NTSC-U func_00135F08, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x28];
    s32 state;
} FrameBuffer;

typedef struct {
    u8 pad[0x130];
    s32 second_field;
    u8 pad134[0x50];
    s32 picture_structure;
    u8 pad188[0x48];
    FrameBuffer *current_frame;
    u8 pad1D4[0xC];
    FrameBuffer *current_top;
    u8 pad1E4[0xC];
    FrameBuffer *current_bottom;
} MpegDecoder;

extern char str_odd_number_of_field_pictures[];
extern char str_unknown_picture_sutructure[];
extern s32 mpeg_error();
extern s32 mpeg_decode_picture_slices(MpegDecoder *);

/* Decodes the slices of the current picture into the buffer for its picture structure and marks
   that buffer valid on success. */
s32 mpeg_dec_picture(MpegDecoder *decoder) {
    FrameBuffer *buffer;
    s32 ok;

    if (decoder->picture_structure == 3 && decoder->second_field != 0) {
        mpeg_error(decoder, str_odd_number_of_field_pictures);
        decoder->second_field = 0;
    }
    switch (decoder->picture_structure) {
    case 3:
        buffer = decoder->current_frame;
        break;
    case 1:
        buffer = decoder->current_top;
        break;
    case 2:
        buffer = decoder->current_bottom;
        break;
    default:
        buffer = decoder->current_frame;
        mpeg_error(decoder, str_unknown_picture_sutructure);
        break;
    }
    ok = mpeg_decode_picture_slices(decoder);
    if (ok != 0) {
        buffer->state = 1;
    }
    return ok;
}
