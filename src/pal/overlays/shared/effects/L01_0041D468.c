/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern vu0_q D_L00_0022CAC0[];
extern s32 D_00223220;
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern void *func_00493A18(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);

/* Throws 15 grey sparks from origin, spread about the direction to a fixed point. */
void func_L01_0041D468(vu0_q *origin) {
    vu0_q position, velocity;
    vu0_q delta;
    f32 angle, speed, tilt, yaw;
    f32 x, y, z;
    f32 scale;
    s32 spin, i;

    delta = vu0_sub_xyz(D_L00_0022CAC0[0], *origin);
    angle = func_00454208(vec_x(delta), vec_y(delta));
    for (i = 14; i >= 0; i--) {
        speed = func_00472EB8(0.5f, 1.0f);
        spin = func_00472F10(1.0f, 2.0f);
        func_00472EB8(0.05f, 0.2f);
        scale = 210000.0f;
        tilt = func_00472EB8(0.0f, 1.3962634f);
        yaw = func_00454328(angle, func_00472F10(0.0f, 1.3962634f));
        velocity = func_004FF8C0(&D_00223220, speed * 0.020000001f, yaw, tilt);
        x = func_00472F10(0.0f, 0.1f);
        y = func_00472F10(0.0f, 0.1f);
        z = func_00472F10(0.0f, 0.1f);
        position = vu0_add_xyz(*origin, vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z)));
        func_00493A18(&position, &velocity, 25, 0x7F, 0x7F7F7F, spin, func_00472EB8(0.05f, 0.2f) * scale, 500.0f, 1.0f,
                      0.0f, 2.0f);
    }
}
