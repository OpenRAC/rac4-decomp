/* cflags: -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern vu0_q D_L01_00221DC0[];
vu0_q *D_L01_00221DD0 = D_L01_00221DC0;
extern vu0_q D_L01_00221DE0[];
vu0_q *D_L01_00221DF0 = D_L01_00221DE0;
extern s32 draw_camera;
extern s32 func_004535C0(void *context, const vu0_q *position, f32 radius, f32 value);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_0046D160(void *, s32, vu0_q *);
extern s32 func_004544C8(vu0_q *sphere, f32 range);
extern s32 func_00454480(s32, s32, f32);
extern void func_L00_005B89A0(s32 *, vu0_q *, s32, s32, s32, s32, f32);

/* n of a whole, as a float. */
static __inline__ f32 fraction(s32 n, s32 whole) {
    return (f32)n / (f32)whole;
}

/* Built with -ffast-math: the disc clamps with min.s and max.s of the compiler (min.s waits for the mul.s before it).
 * fraction, reach and level keep the divisions and products as they are written; the flag regroups them otherwise. */
/* Draws the four flame layers at the engine joint of the object. */
void func_L01_004A8368(u8 *moby) {
    vu0_q m[4];
    vu0_q q[4];
    vu0_q nozzle[1];
    vu0_q pos[1];
    vu0_q bound[1];
    f32 scroll, side_mul, len_mul, alpha_mul, age, length, side, radius, back, reach, level;
    s32 i, color, alpha, lo;

    pos[0] = vu0_turn_point(*D_L01_00221DF0, (vu0_q *)(moby + 0xC0), *(vu0_q *)(moby + 0x10));
    if (func_004535C0(&draw_camera, pos, (f32)*(s16 *)(moby + 0x32), 4.0f) != -1) {
        scroll = fraction(game_frame_count % 5, 5);
        side_mul = func_00475FB0(0.75f, 1.0f, 1.0f);
        len_mul = func_00475FB0(0.0f, 1.0f, 1.0f);
        alpha_mul = func_00475FB0(0.5f, 1.0f, 1.0f);
        level = (f32)moby[0x23] * 0.0078125f;
        alpha_mul *= level;
        func_0046D160(moby, 6, m);
        alpha_mul = alpha_mul < 1.0f ? alpha_mul : 1.0f;
        alpha_mul = alpha_mul > 0.0f ? alpha_mul : 0.0f;
        nozzle[0] = vu0_turn4(*D_L01_00221DD0, m);
        m[3] = vu0_add_xyz(m[3], nozzle[0]);
        for (i = 0; i < 4; i++) {
            age = fraction((game_frame_count + i * 4) % 17, 17);
            age *= age;
            side = (age * -0.25f + 0.35f) * side_mul;
            reach = age * 1.25f;
            length = reach * len_mul + 0.25f;
            if (side < length) {
                radius = (length + side * side / length) * 0.5f;
                back = radius;
            } else {
                radius = side;
                back = length;
            }
            bound[0] = vu0_set_w(vu0_sub_xyz(m[3], vu0_scale_xyz(m[2], vu0_float_x(back))), vu0_w_float(radius));
            if (func_004544C8(bound, 1e20f) == -1) {
                continue;
            }
            color = func_00454480(0xC0804020, 0xC0804020, age);
            lo = color & 0xFFFFFF;
            alpha = (s32)((f32)((u32)(color & 0xFF000000) >> 24) * alpha_mul);
            color = lo | (alpha << 24);
            {
                vu0_q c = vu0_scale_xyz(m[2], vu0_float_x(length));
                vu0_q s = vu0_float_x(side);
                vu0_q a = vu0_scale_xyz(m[0], s);
                vu0_q b = vu0_scale_xyz(m[1], s);
                vu0_q d = vu0_sub_xyz(m[3], c);
                q[0] = a;
                q[1] = b;
                q[3] = d;
                q[2] = c;
            }
            func_L00_005B89A0(&draw_camera, q, 0x15, color, 5, 1, scroll + age);
        }
    }
}
