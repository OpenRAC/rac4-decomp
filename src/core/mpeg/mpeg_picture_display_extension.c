/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00134EE0 (NTSC-U func_00134EE0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x14C];
    s32 f14C;
    u8 pad150[0x184 - 0x150];
    s32 f184;
    s32 f188;
    u8 pad18C[0x194 - 0x18C];
    s32 f194;
    u8 pad198[0x19C - 0x198];
    s32 f19C[3];
    s32 f1A8[3];
} MpegDecoder;

extern u32 mpeg_get_bits();

/* Reads a picture display extension: one to three frame center offset pairs, depending on the
   sequence and picture flags. */
void mpeg_picture_display_extension(MpegDecoder *decoder)
{
    s32 offset_count;
    s32 i;

    if (decoder->f14C != 0) {
        if (decoder->f194 != 0) {
            offset_count = decoder->f188 ? 3 : 2;
        } else {
            offset_count = 1;
        }
    } else {
        if (decoder->f184 != 3) {
            offset_count = 1;
        } else {
            offset_count = decoder->f194 ? 3 : 2;
        }
    }
    for (i = 0; i < offset_count; i++) {
        decoder->f19C[i] = mpeg_get_bits(decoder, 16);
        mpeg_get_bits(decoder, 1);
        decoder->f1A8[i] = mpeg_get_bits(decoder, 16);
        mpeg_get_bits(decoder, 1);
    }
}
