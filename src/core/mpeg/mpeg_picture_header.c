/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00134460 (NTSC-U func_00134460, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x160];
    s32 coding_type;
    s32 full_pel_forward;
    s32 forward_f_code;
    s32 full_pel_backward;
    s32 backward_f_code;
    u8 pad174[0x1BC - 0x174];
    s32 display_number;
    u8 pad1C0[0x85C - 0x1C0];
    s32 gop_base_number;
    s32 max_display_number;
    s32 new_gop;
} MpegDecoder;

extern u32 mpeg_get_bits();
extern void mpeg_header_skip_bits();
extern void mpeg_extension_and_user_data();

/* Reads a picture header (temporal reference, picture type, motion vector codes) and its
   extensions, then computes the picture's display number. */
void mpeg_picture_header(MpegDecoder *decoder)
{
    s32 temporal_reference;
    s32 var1;
    s32 var2;

    temporal_reference = mpeg_get_bits(decoder, 10);
    decoder->coding_type = mpeg_get_bits(decoder, 3);
    mpeg_get_bits(decoder, 16);
    if (decoder->coding_type == 2 || decoder->coding_type == 3) {
        decoder->full_pel_forward = mpeg_get_bits(decoder, 1);
        decoder->forward_f_code = mpeg_get_bits(decoder, 3);
    }
    if (decoder->coding_type == 3) {
        decoder->full_pel_backward = mpeg_get_bits(decoder, 1);
        decoder->backward_f_code = mpeg_get_bits(decoder, 3);
    }
    while (mpeg_get_bits(decoder, 1) != 0) {
        mpeg_header_skip_bits(decoder, 8);
    }
    mpeg_extension_and_user_data(decoder);
    var1 = 0;
    var2 = 0;
    if (decoder->coding_type != 3 && temporal_reference != 0) {
        if (temporal_reference < 0) {
            var1 = decoder->new_gop == 0;
        }
        decoder->new_gop = 0;
        var2 = temporal_reference;
    }
    decoder->display_number = decoder->gop_base_number + temporal_reference;
    if (var1 && var2 >= temporal_reference) {
        decoder->display_number += 0x400;
    }
    decoder->max_display_number = (decoder->max_display_number < decoder->display_number) ? decoder->display_number : decoder->max_display_number;
}
