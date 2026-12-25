#include "common.h"

typedef struct { char _p0[0xC4]; s32 fC4; char _pc8[0x24]; u32 fEC, fF0, fF4, fF8; } MpegDecoder;
typedef struct { char _p0[0x40]; MpegDecoder *f40; } Mpeg;
void func_001418E8(Mpeg *);
/* Decodes until one picture has been written to the given buffer (addressed uncached) in the raw
   macroblock format, with `max_macroblocks` as its size. */
void func_00142150(Mpeg *mpeg, u32 buffer, s32 max_macroblocks) {
    MpegDecoder *decoder = mpeg->f40;
    decoder->fC4 = 1;
    decoder->fEC = (buffer & 0x0FFFFFFF) | 0x20000000;
    decoder->fF8 = max_macroblocks;
    decoder->fF4 = 0;
    decoder->fF0 = 0;
    func_001418E8(mpeg);
}
