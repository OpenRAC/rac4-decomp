/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00132AD8 (NTSC-U func_00132AD8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad[0x1C];
    s32 x1C;
    u8 pad20[0x120];
} MacroblockState;

typedef struct {
    u8 pad[0x160];
    s32 x160;
    u8 pad164[0x20];
    s32 x184;
    u8 pad188[0x38];
    s32 x1C0;
    u8 pad1C4[0x4FC];
    MacroblockState f6C0[1];
} MpegDecoder;

typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[8];
    s32 x10;
    s32 x14;
} MotionPredictors;

extern char D_00195288[];
extern s32 mpeg_error();

/* Sets up a skipped macroblock: marks it as having no coded data, resets the predictors for a P
   picture, chooses the prediction type and clears the intra flag. Returns 0 if the picture type
   is I. */
s32 mpeg_skip_macroblock(MpegDecoder *decoder, MotionPredictors *predictors, s32 *motion_type, s32 *field_selects, s32 *mb_type) {
    s32 ret;
    s32 t;

    ret = 1;
    decoder->f6C0[*(s32 *)((u8 *)decoder + 0x820)].x1C = 1;
    decoder->x1C0 = 1;
    if (decoder->x160 == 2) {
        predictors->x14 = 0;
        predictors->x10 = 0;
        predictors->x4 = 0;
        predictors->x0 = 0;
    }
    if (decoder->x184 == 3) {
        *motion_type = 2;
    } else {
        *motion_type = 1;
        t = decoder->x184 == 2;
        field_selects[1] = t;
        field_selects[0] = t;
    }
    if (decoder->x160 == 1) {
        mpeg_error(decoder, D_00195288);
        ret = 0;
    }
    *mb_type &= ~1;
    return ret;
}
