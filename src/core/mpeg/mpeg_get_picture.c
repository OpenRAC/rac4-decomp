#include "common.h"
#include "names/core.h"

typedef struct { char _p0[0xC4]; s32 convert_output; char _pc8[0x24]; u32 output_buffer, output_width, output_height, output_max_macroblocks; } MpegDecoder;
typedef struct { char _p0[0x40]; MpegDecoder *decoder; } Mpeg;
s32 mpeg_decode_until_output(Mpeg *);
/* Decodes until one picture has been written to the given buffer (addressed uncached) in the raw
   macroblock format, with `max_macroblocks` as its size. */
s32 mpeg_get_picture(Mpeg *mpeg, u32 buffer, s32 max_macroblocks) {
    MpegDecoder *decoder = mpeg->decoder;
    decoder->convert_output = 1;
    decoder->output_buffer = (buffer & 0x0FFFFFFF) | 0x20000000;
    decoder->output_max_macroblocks = max_macroblocks;
    decoder->output_height = 0;
    decoder->output_width = 0;
    return mpeg_decode_until_output(mpeg);
}
