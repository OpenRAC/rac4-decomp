/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00134460 (NTSC-U func_00134460, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x160];
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    u8 pad174[0x1BC - 0x174];
    s32 f1BC;
    u8 pad1C0[0x85C - 0x1C0];
    s32 f85C;
    s32 f860;
    s32 f864;
} MpegDecoder;

extern u32 mpeg_get_bits();
extern void func_00141140();
extern void mpeg_extension_and_user_data();

/* Reads a picture header (temporal reference, picture type, motion vector codes) and its
   extensions, then computes the picture's display number. */
void mpeg_picture_header(MpegDecoder *decoder)
{
    s32 temporal_reference;
    s32 var1;
    s32 var2;

    temporal_reference = mpeg_get_bits(decoder, 10);
    decoder->f160 = mpeg_get_bits(decoder, 3);
    mpeg_get_bits(decoder, 16);
    if (decoder->f160 == 2 || decoder->f160 == 3) {
        decoder->f164 = mpeg_get_bits(decoder, 1);
        decoder->f168 = mpeg_get_bits(decoder, 3);
    }
    if (decoder->f160 == 3) {
        decoder->f16C = mpeg_get_bits(decoder, 1);
        decoder->f170 = mpeg_get_bits(decoder, 3);
    }
    while (mpeg_get_bits(decoder, 1) != 0) {
        func_00141140(decoder, 8);
    }
    mpeg_extension_and_user_data(decoder);
    var1 = 0;
    var2 = 0;
    if (decoder->f160 != 3 && temporal_reference != 0) {
        if (temporal_reference < 0) {
            var1 = decoder->f864 == 0;
        }
        decoder->f864 = 0;
        var2 = temporal_reference;
    }
    decoder->f1BC = decoder->f85C + temporal_reference;
    if (var1 && var2 >= temporal_reference) {
        decoder->f1BC += 0x400;
    }
    decoder->f860 = (decoder->f860 < decoder->f1BC) ? decoder->f1BC : decoder->f860;
}
