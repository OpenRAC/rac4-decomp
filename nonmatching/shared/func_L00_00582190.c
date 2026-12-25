/* Not matching yet: BYTES 137/260 (45 words differ) (tools/try_func.py func_L00_00582190 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 p0[0x10];
    vu0_q f10;
    u8 p20[0xA0];
    vu0_q fC0[3];
} Moby;

extern s32 D_00222268;
extern void func_00450970(void *, vu0_q *, f32, f32, s32, u32, u32, u32, u32, s32, s32);

static __inline__ vu0_q add_all(vu0_q v, vu0_q amount) {
    __asm__("vaddx.xyz %0, %0, %1x" : "+j"(v) : "j"(amount));
    return v;
}

static __inline__ void set_rows(vu0_q *m, const vu0_q *axes, vu0_q place, f32 amount) {
    vu0_q far = vu0_const_x(0x40133333);
    vu0_q high = vu0_const_x(0x3FA00000);
    vu0_q flat = vu0_const_x(0);
    vu0_q wide = vu0_const_x(0x40000000);
    vu0_q x = axes[0], y = axes[1], z = axes[2], ahead;

    ahead = vu0_scale_xyz(x, far);
    z = vu0_scale_xyz(z, high);
    y = vu0_scale_xyz(y, wide);
    x = vu0_scale_xyz(x, flat);
    ahead = vu0_add_xyz(ahead, place);
    m[0] = x;
    m[1] = add_all(y, vu0_float_x(amount * 1.75f));
    m[2] = add_all(z, vu0_float_x(amount));
    m[3] = ahead;
}

/* Draws the glow in front of a moby: a flat square whose size and brightness follow amount. */
void func_L00_00582190(Moby *moby, f32 amount) {
    vu0_q m[4];

    set_rows(m, moby->fC0, moby->f10, amount);
    func_00450970(&D_00222268, m, amount * 0.5f + 0.25f, 0.0f, 0x20, 0x808080, 0x7F808080, 0x80808080, 0x80808080, 0x4D, -1);
}
