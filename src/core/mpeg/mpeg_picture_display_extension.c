/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00134EE0 (NTSC-U func_00134EE0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x14C];
    s32 progressive_sequence;
    u8 pad150[0x184 - 0x150];
    s32 picture_structure;
    s32 top_field_first;
    u8 pad18C[0x194 - 0x18C];
    s32 repeat_first_field;
    u8 pad198[0x19C - 0x198];
    s32 center_horizontal_offsets[3];
    s32 center_vertical_offsets[3];
} MpegDecoder;

extern u32 mpeg_get_bits();

/* Reads a picture display extension: one to three frame center offset pairs, depending on the
   sequence and picture flags. */
void mpeg_picture_display_extension(MpegDecoder *decoder)
{
    s32 offset_count;
    s32 i;

    if (decoder->progressive_sequence != 0) {
        if (decoder->repeat_first_field != 0) {
            offset_count = decoder->top_field_first ? 3 : 2;
        } else {
            offset_count = 1;
        }
    } else {
        if (decoder->picture_structure != 3) {
            offset_count = 1;
        } else {
            offset_count = decoder->repeat_first_field ? 3 : 2;
        }
    }
    for (i = 0; i < offset_count; i++) {
        decoder->center_horizontal_offsets[i] = mpeg_get_bits(decoder, 16);
        mpeg_get_bits(decoder, 1);
        decoder->center_vertical_offsets[i] = mpeg_get_bits(decoder, 16);
        mpeg_get_bits(decoder, 1);
    }
}
