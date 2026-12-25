/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"

extern u32 mpeg_get_bits();
typedef struct {
    u8 pad0[0xE8];
    s32 first_structure;
    u8 padEC[0x174 - 0xEC];
    s32 f174;
    s32 f178;
    s32 f17C;
    s32 f180;
    s32 picture_structure;
    s32 top_field_first;
    s32 frame_pred_frame_dct;
    s32 concealment_vectors;
    s32 repeat_first_field;
    s32 progressive_frame;
} Type1;

/* Reads a picture coding extension and passes its flags on to the video decoder. */
void func_00140D30(Type1 *dec)
{
    s32 bits;
    s32 composite;
    u8 v_axis, field_sequence, sub_carrier, burst_amplitude, sub_carrier_phase;

    dec->f174 = mpeg_get_bits(dec, 4);
    dec->f178 = mpeg_get_bits(dec, 4);
    dec->f17C = mpeg_get_bits(dec, 4);
    dec->f180 = mpeg_get_bits(dec, 4);
    bits = mpeg_get_bits(dec, 2);
    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xFFFCFFFF) | (bits << 16);
    bits = mpeg_get_bits(dec, 2);
    dec->picture_structure = bits;
    if (dec->first_structure == 0) {
        dec->first_structure = bits;
    }
    dec->top_field_first = mpeg_get_bits(dec, 1);
    dec->frame_pred_frame_dct = mpeg_get_bits(dec, 1);
    dec->concealment_vectors = mpeg_get_bits(dec, 1);
    bits = mpeg_get_bits(dec, 1);
    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xFFBFFFFF) | (bits << 22);
    bits = mpeg_get_bits(dec, 1);
    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xFFDFFFFF) | (bits << 21);
    bits = mpeg_get_bits(dec, 1);
    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xFFEFFFFF) | (bits << 20);
    dec->repeat_first_field = mpeg_get_bits(dec, 1);
    mpeg_get_bits(dec, 1);
    dec->progressive_frame = mpeg_get_bits(dec, 1);
    composite = mpeg_get_bits(dec, 1);
    if (composite) {
        v_axis = mpeg_get_bits(dec, 1);
        field_sequence = mpeg_get_bits(dec, 3);
        sub_carrier = mpeg_get_bits(dec, 1);
        burst_amplitude = mpeg_get_bits(dec, 7);
        sub_carrier_phase = mpeg_get_bits(dec, 8);
    }
}
