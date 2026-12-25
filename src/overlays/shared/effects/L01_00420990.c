/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

extern u8 quad_corners[4];
extern u8 D_002239D0[4];
extern f32 D_00396020[][3];
extern s32 D_00396218[];
extern f32 D_003962C0[];
extern void gs_set_register_cached(void *, s32, u64, s32);
extern u64 func_00448F98(s32, s32);
extern void func_0044AD28(void);
extern f32 func_00453BA0(f32);
extern f32 math_cos(f32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern void func_0044CC28(s32, void *, void *, void *, s32);

/* Sets w to 1. */
static __inline__ vu0_q with_unit_w(vu0_q v)
{
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Draws a textured band of a sphere: 20 segments over an angle of yaw between two angles of pitch, all in degrees,
   moved by a matrix, in one colour, added to the picture when additive is set. */
void func_L01_00420990(vu0_q *matrix, f32 sweep, f32 low, f32 high, s32 texture, s32 colour, s32 additive)
{
    f32 radians;
    f32 segments;
    f32 step;
    s32 i;

    gs_set_register_cached(quad_corners, 8, 0, 0);
    gs_set_register_cached(quad_corners, 0x14, 0xFF9000000260, 0);
    gs_set_register_cached(quad_corners, 0x47, 0x513F1, 0);
    gs_set_register_cached(quad_corners, 6, func_00448F98(texture, 1), 0);
    if (additive) {
        gs_set_register_cached(quad_corners, 0x42, 0x8000000048, 0);
    } else {
        gs_set_register_cached(quad_corners, 0x42, 0x8000000041, 0);
    }
    radians = 0.017453292f;
    func_0044AD28();
    segments = 20.0f;
    for (step = sweep * radians / segments, i = 0; i < 42; i += 2) {
        f32 t = i / 2;
        f32 angle = func_00453BA0(t * step);
        f32 u;
        vu0_q direction;
        vu0_q point[1];

        math_cos(angle);
        u = t / segments;
        D_00396218[i] = colour;
        D_00396218[i + 1] = colour;
        D_003962C0[i * 2] = u;
        D_003962C0[i * 2 + 1] = 0.0f;
        D_003962C0[i * 2 + 2] = u;
        D_003962C0[i * 2 + 3] = 1.0f;
        direction = with_unit_w(vector_from_angles(D_002239D0, 1.0f, angle, low * radians));
        point[0] = vu0_turn4(direction, matrix);
        D_00396020[i][0] = vec_x(point[0]);
        D_00396020[i][1] = vec_y(point[0]);
        D_00396020[i][2] = vec_z(point[0]);
        direction = with_unit_w(vector_from_angles(D_002239D0, 1.0f, angle, high * radians));
        point[0] = vu0_turn4(direction, matrix);
        D_00396020[i + 1][0] = vec_x(point[0]);
        D_00396020[i + 1][1] = vec_y(point[0]);
        D_00396020[i + 1][2] = vec_z(point[0]);
    }
    func_0044CC28(42, D_00396020, D_00396218, D_003962C0, 1);
}
