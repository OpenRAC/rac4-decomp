/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00131ED0 (NTSC-U func_00131ED0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 destination;
    u8 pad4[0x138 - 4];
    s32 not_coded;
    u8 pad13C[0x140 - 0x13C];
} MacroblockState;

typedef struct {
    u8 pad0[0x12C];
    s32 error;
    u8 pad130[0x160 - 0x130];
    s32 coding_type;
    s32 full_pel_forward;
    s32 forward_f_code;
    s32 full_pel_backward;
    s32 backward_f_code;
    s32 forward_horizontal_f_code;
    s32 forward_vertical_f_code;
    s32 backward_horizontal_f_code;
    s32 backward_vertical_f_code;
    s32 picture_structure;
    s32 top_field_first;
    s32 frame_pred_frame_dct;
    s32 concealment_vectors;
    u8 pad194[0x1C0 - 0x194];
    s32 reset_dc;
    s32 quantizer_scale_code;
    u8 pad1C8[0x5A4 - 0x1C8];
    MacroblockState blk[1];
    u8 pad6E4[0x820 - 0x6E4];
    s32 current_buffer;
    s32 f824;
    s32 refill_needed;
    s32 last_command;
    u8 pad830[0x848 - 0x830];
    s32 next_bits;
    s32 bits_valid;
    u8 pad850[0x858 - 0x850];
    s32 is_mpeg2;
} MpegDecoder;

extern void mpeg_bits_wait_ipu();
extern long mpeg_ipu_wait_result();
extern s32 mpeg_error();
extern s32 mpeg_get_bits();
extern void mpeg_read_motion_vectors();
extern void mpeg_decode_motion_vector();
extern void mpeg_macroblock_skip_bits();
extern void mpeg_start_ipu_output_dma();
extern char str_invalid_macroblock_type_code_0[];

static __inline__ void var1(MpegDecoder *p, u32 cmd)
{
    u32 m;

    *(volatile u32 *)0x10002000 = cmd;
    m = cmd & 0xF0000000;
    p->last_command = m;
    if (m == 0x20000000 || m == 0x30000000 || m == 0x40000000) {
        p->refill_needed = 0;
    } else {
        p->refill_needed = 1;
    }
}

/* Reads one macroblock header through the IPU (type, motion type, DCT type, quantiser scale and
   motion vectors), resets predictors as required and issues the block decode command. Returns 0
   on a stream error. */
s32 mpeg_decode_macroblock(MpegDecoder *decoder, s32 *mb_type, s32 *motion_type, s32 *dct_type, s32 *motion_vectors, s32 *field_selects, s32 dmvector)
{
    long r;
    u32 bp;
    long top;
    s32 s;
    s32 fwd;
    s32 bwd;
    s32 var2;
    s32 var3;
    s32 v;

    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xF8FFFFFF) | (decoder->coding_type << 24);
    mpeg_bits_wait_ipu(decoder);
    var1(decoder, 0x34000000);
    r = mpeg_ipu_wait_result(decoder);
    bp = *(volatile u32 *)0x10002020;
    top = *(volatile long *)0x10002030;
    decoder->next_bits = top;
    if (top < 0) {
        decoder->bits_valid = -(bp & 0x1F) & 0x1F;
    } else {
        decoder->bits_valid = 0x20;
    }
    decoder->error = (s32)r == 0;
    s = (s16)r;
    *mb_type = s;
    if (s == 0) {
        mpeg_error(decoder, str_invalid_macroblock_type_code_0);
        decoder->error = 1;
        return 0;
    }
    if (s & 0xC) {
        if (decoder->picture_structure == 3 && decoder->frame_pred_frame_dct != 0) {
            *motion_type = 2;
        } else {
            *motion_type = mpeg_get_bits(decoder, 2);
        }
    } else if (s & 1) {
        if (decoder->concealment_vectors != 0) {
            *motion_type = (decoder->picture_structure == 3) ? 2 : 1;
        }
    }
    if (decoder->picture_structure == 3) {
        fwd = (*motion_type == 1) ? 2 : 1;
        bwd = (*motion_type == 2);
    } else {
        fwd = (*motion_type == 2) ? 2 : 1;
        bwd = 0;
    }
    var2 = (*motion_type == 3);
    var3 = 0;
    if (!bwd) {
        var3 = (decoder->picture_structure == 3);
    }
    *dct_type = (decoder->picture_structure == 3 && decoder->frame_pred_frame_dct == 0 && (*mb_type & 3)) ? mpeg_get_bits(decoder, 1) : 0;
    if (*mb_type & 0x10) {
        decoder->quantizer_scale_code = mpeg_get_bits(decoder, 5);
    }
    if ((*mb_type & 8) || ((*mb_type & 1) && decoder->concealment_vectors != 0)) {
        if (decoder->is_mpeg2 != 0) {
            mpeg_read_motion_vectors(decoder, motion_vectors, dmvector, field_selects, 0, fwd, bwd, decoder->forward_horizontal_f_code - 1, decoder->forward_vertical_f_code - 1, var2, var3);
        } else {
            mpeg_decode_motion_vector(decoder, motion_vectors, dmvector, decoder->forward_f_code - 1, decoder->forward_f_code - 1, 0, 0, decoder->full_pel_forward);
        }
    }
    if (decoder->error != 0) {
        return 0;
    }
    if (*mb_type & 4) {
        if (decoder->is_mpeg2 != 0) {
            mpeg_read_motion_vectors(decoder, motion_vectors, dmvector, field_selects, 1, fwd, bwd, decoder->backward_horizontal_f_code - 1, decoder->backward_vertical_f_code - 1, 0, var3);
        } else {
            mpeg_decode_motion_vector(decoder, motion_vectors + 2, dmvector, decoder->backward_f_code - 1, decoder->backward_f_code - 1, 0, 0, decoder->full_pel_backward);
        }
    }
    if (decoder->error != 0) {
        return 0;
    }
    if ((*mb_type & 1) && decoder->concealment_vectors != 0) {
        mpeg_macroblock_skip_bits(decoder, 1);
    }
    if (*mb_type & 3) {
        mpeg_start_ipu_output_dma(decoder->blk[decoder->current_buffer].destination, 0x300);
        mpeg_bits_wait_ipu(decoder);
        var1(decoder, ((*mb_type & 1) << 27) | (((*dct_type << 25) | (decoder->reset_dc << 26)) | ((decoder->quantizer_scale_code << 16) | 0x20000000)));
    } else {
        decoder->blk[decoder->current_buffer].not_coded = 1;
    }
    decoder->reset_dc = 0;
    if (decoder->error != 0) {
        return 0;
    }
    if (!(*mb_type & 1)) {
        decoder->reset_dc = 1;
    }
    if ((*mb_type & 1) && decoder->concealment_vectors == 0) {
        motion_vectors[5] = 0;
        motion_vectors[4] = 0;
        motion_vectors[1] = 0;
        motion_vectors[0] = 0;
        motion_vectors[7] = 0;
        motion_vectors[6] = 0;
        motion_vectors[3] = 0;
        motion_vectors[2] = 0;
    }
    if (decoder->coding_type == 2 && !(*mb_type & 9)) {
        motion_vectors[5] = 0;
        motion_vectors[4] = 0;
        motion_vectors[1] = 0;
        motion_vectors[0] = 0;
        if (decoder->picture_structure == 3) {
            *motion_type = 2;
        } else {
            *motion_type = 1;
            *field_selects = (decoder->picture_structure == 2);
        }
    }
    return 1;
}
