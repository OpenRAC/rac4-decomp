/* Not matching yet: BYTES 75/260 (28 words differ) (tools/try_func.py func_00424600 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xA0];
    vu0_q basis[4];
} Moby;

extern s32 D_00221288[2];
extern void func_00450970(void *, vu0_q *, s32, s32, s32, s32, s32, s32, s32, f32, f32);

static __inline__ vu0_q add_x_xyz(vu0_q v, vu0_q x) {
    __asm__("vaddx.xyz %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Draws a flat glow in front of an object that grows and brightens with its strength. */
void func_00424600(Moby *moby, f32 strength) {
    vu0_q m[4];
    vu0_q *b = moby->basis, *p = m;
    vu0_q side, front, up, back;

    front = add_x_xyz(vu0_scale_xyz(b[1], vu0_const_x(0x40000000)), vu0_float_x(strength * 1.75f));
    up = add_x_xyz(vu0_scale_xyz(b[2], vu0_const_x(0x3FA00000)), vu0_float_x(strength));
    side = vu0_scale_xyz(b[0], vu0_const_x(0));
    back = vu0_add_xyz(vu0_scale_xyz(b[0], vu0_const_x(0x40133333)), moby->pos);
    p[0] = side;
    p[1] = front;
    p[2] = up;
    p[3] = back;
    func_00450970(D_00221288, m, 0x20, 0x808080, 0x7F808080, 0x80808080, 0x80808080, 0x4D, -1, strength * 0.5f + 0.25f, 0.0f);
}
