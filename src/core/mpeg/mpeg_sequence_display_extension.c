/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00134DB8 (NTSC-U func_00134DB8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern u32 mpeg_get_bits();

typedef struct {
    u8 pad[0x154];
    s32 matrix_coefficients;
    s32 display_width;
    s32 display_height;
} MpegDecoder;

/* Reads a sequence display extension, storing the matrix coefficients and the display width and
   height. */
void mpeg_sequence_display_extension(MpegDecoder *decoder) {
    mpeg_get_bits(decoder, 3);
    if (mpeg_get_bits(decoder, 1)) {
        mpeg_get_bits(decoder, 8);
        mpeg_get_bits(decoder, 8);
        decoder->matrix_coefficients = mpeg_get_bits(decoder, 8);
    }
    decoder->display_width = mpeg_get_bits(decoder, 14);
    mpeg_get_bits(decoder, 1);
    decoder->display_height = mpeg_get_bits(decoder, 14);
}
