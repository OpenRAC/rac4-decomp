/* cflags: @divpad -mvu0-use-vf0-vf5 */
/* PAL near miss. BYTES 66/436 (22 words differ).
 * Check: python3 tools/check_func.py --version pal func_L15_004DDDB8 nonmatching/pal/l15_control_level/func_L15_004DDDB8.c --diff */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x260];
    f32 progress;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q rows[3];
} Moby;

typedef struct {
    s32 f0;
    s32 color;
    s32 edge;
    f32 low;
    f32 high;
} Effect;

extern s32 D_L15_002225A8[1];
extern s32 D_0021DE40[1];
extern Effect D_L15_003AAA90;
extern f32 func_00475FB0(f32, f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern void func_L00_005B95A0(void *, vu0_q *, void *, s32, f32);

static __inline__ void scaled_frame(vu0_q *out, const vu0_q *rows, f32 scale) {
    vu0_q factor;

    out[0] = rows[0];
    out[1] = rows[1];
    out[2] = rows[2];
    vu0_store_unit(&out[3]);
    factor = vu0_float_x(scale);
    out[0] = vu0_scale_xyz(out[0], factor);
    out[1] = vu0_scale_xyz(out[1], factor);
    out[2] = vu0_scale_xyz(out[2], factor);
}


/* Draws the effect of a moby around it, a little below, which shrinks and changes colour with its progress. */
void func_L15_004DDDB8(Moby *moby) {
    vu0_q matrix[4];
    vu0_q pos;
    Vars *vars = moby->vars;
    f32 progress;

    if (vars == 0) {
        return;
    }
    progress = vars->progress;
    pos = moby->pos;
    pos = vu0_add_z(pos, vu0_const_x(0xBF800000));
    pos = vu0_set_w(pos, vu0_w_bits(0x40E00000));
    pos = vu0_add_w(pos, vu0_float_x((1.0f - progress) * 7.0f));
    D_L15_003AAA90.low = func_00475FB0(0.0f, 0.1f, progress);
    D_L15_003AAA90.high = func_00475FB0(0.0f, 0.4f, progress);
    D_L15_003AAA90.color = func_00454480(0xFFD0A0, 0x20FFD0A0, progress);
    D_L15_003AAA90.edge = func_00454480(0xFFD0A0, 0xA0FFD0A0, progress);
    scaled_frame(matrix, moby->rows, vu0_lane_w(pos));
    matrix[3] = pos;
    func_L00_005B95A0(D_L15_002225A8, matrix, &D_L15_003AAA90, 0, (f32)(((s32)moby + D_0021DE40[0]) % 60) / 60.0f);
}
