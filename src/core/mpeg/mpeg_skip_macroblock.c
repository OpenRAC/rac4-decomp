/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00132AD8 (NTSC-U func_00132AD8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x1C];
    s32 not_coded;
    u8 pad20[0x120];
} MacroblockState;

typedef struct {
    u8 pad[0x160];
    s32 coding_type;
    u8 pad164[0x20];
    s32 picture_structure;
    u8 pad188[0x38];
    s32 reset_dc;
    u8 pad1C4[0x4FC];
    MacroblockState blocks[1];
} MpegDecoder;

typedef struct {
    s32 first_forward_x;
    s32 first_forward_y;
    u8 pad8[8];
    s32 second_forward_x;
    s32 second_forward_y;
} MotionPredictors;

extern char str_skiped_macroblock_in_i_picure_is[];
extern s32 mpeg_error();

/* Sets up a skipped macroblock: marks it as having no coded data, resets the predictors for a P
   picture, chooses the prediction type and clears the intra flag. Returns 0 if the picture type
   is I. */
s32 mpeg_skip_macroblock(MpegDecoder *decoder, MotionPredictors *predictors, s32 *motion_type, s32 *field_selects, s32 *mb_type) {
    s32 ret;
    s32 t;

    ret = 1;
    decoder->blocks[*(s32 *)((u8 *)decoder + 0x820)].not_coded = 1;
    decoder->reset_dc = 1;
    if (decoder->coding_type == 2) {
        predictors->second_forward_y = 0;
        predictors->second_forward_x = 0;
        predictors->first_forward_y = 0;
        predictors->first_forward_x = 0;
    }
    if (decoder->picture_structure == 3) {
        *motion_type = 2;
    } else {
        *motion_type = 1;
        t = decoder->picture_structure == 2;
        field_selects[1] = t;
        field_selects[0] = t;
    }
    if (decoder->coding_type == 1) {
        mpeg_error(decoder, str_skiped_macroblock_in_i_picure_is);
        ret = 0;
    }
    *mb_type &= ~1;
    return ret;
}
