/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

f32 D_0021E414 = 0.1375f;
f32 D_0021E418 = 0.0275f;
extern vu0_q D_0022FD10[];
extern s32 rand_int(s32, s32);
extern u8 *func_004932F0(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);

/* Draws a two-layer sparkle of random alpha at each of 25 points and lets the point drift down. */
void func_L01_005312D0(void)
{
    vu0_q zero;
    vu0_q fall;
    vu0_q xy;
    vu0_q zw;
    s32 color1;
    s32 color2;
    vu0_q *point;
    s32 i;
    s32 alpha;
    u8 *particle;

    zero = vu0_zero_r();
    color1 = 0x7F2020;
    color2 = 0xFF4040;
    xy = vu0_xy_const(0, 0);
    zw = vu0_z_const(0x3F800000);
    fall = vu0_join(xy, zw);
    point = D_0022FD10;
    for (i = 0; i < 25; i++) {
        alpha = rand_int(0, 0x6F) << 24;
        particle = func_004932F0(point, 0xC, D_0021E414 * 0.5f, D_0021E414, color1 | alpha, 0, 1, zero, 0.0f, 0);
        if (particle) {
            particle[9] = 0x74;
        }
        particle = func_004932F0(point, 0xC, D_0021E418 * 0.5f, D_0021E418, color2 | alpha, 1, 1, zero, 0.0f, 0);
        if (particle) {
            particle[9] = 0x74;
        }
        fall = vu0_resize_at(&fall, -0.0027777778f);
        *point = vu0_add_xyz(*point, fall);
        point++;
    }
}
