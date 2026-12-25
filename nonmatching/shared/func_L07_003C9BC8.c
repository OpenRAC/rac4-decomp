/* Not matching yet: BYTES 4/288 (2 words differ) (tools/try_func.py func_L07_003C9BC8 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad00[0x14];
    f32 fade;
    u8 pad18[8];
    vu0_q pos;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern u8 D_00222410[8];
extern u8 D_00222428[8];
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern s32 func_L00_005C07A8(s32, s32, f32);
extern void func_L01_00555028(void *, const vu0_q *, s32, s32, f32, f32, f32, s32, s32, s32);

static __inline__ void unit(vu0_q *m) {
    vu0_q a = vu0_copy(vu0_unit_r()), b, c, d;

    b = vu0_rotate_lanes(a);
    c = vu0_rotate_lanes(b);
    d = vu0_rotate_lanes(c);
    m[0] = d; m[1] = c; m[2] = b; m[3] = a;
}

/* Draws the glowing cone under an object, black and fading in with it. */
void func_L07_003C9BC8(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q m[4];
    vu0_q wide, tall, down;
    s32 color;

    wide = vu0_const_x(0x40B00000);
    unit(m);
    m[1] = vu0_scale_xyz(m[1], wide);
    m[0] = vu0_scale_xyz(m[0], wide);
    m[2] = vu0_scale_xyz(m[2], vu0_const_x(0x41980000));
    m[3] = vu0_add_xyz(vars->pos, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0xC18D999A, 0x3F800000)));
    func_0044D2B8(D_00222410, 1, 1, 1);
    func_0044D538(D_00222410, 0x16);
    color = (s32)0xFF000000;
    if (vars->fade < 1.0f) {
        color = func_L00_005C07A8((s32)0x80000000, (s32)0xFF000000, vars->fade);
    }
    func_L01_00555028(D_00222428, m, color, color, 0.0f, 0.0f, 1.0f, 0x10, 0, 1);
}
