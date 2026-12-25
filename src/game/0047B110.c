/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern s32 D_00221270;
extern s32 *D_00221274;
extern void *D_00221278;
extern vu0_q D_00229BE0[];
extern vu0_q D_003CFFF0[];
extern u8 D_003D0030[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(void *, const void *, s32);

/* Turns a point by a matrix. */
static __inline__ void place(vu0_q *out, vu0_q point, const vu0_q *m)
{
    vu0_q turned[1];

    turned[0] = vu0_turn4(point, m);
    *out = turned[0];
}

/* Makes a matrix that faces the camera, with its place moved along the view by a distance. */
static __inline__ void face_camera(const vu0_q *position, vu0_q *m, f32 size, f32 distance)
{
    vu0_q ahead = D_00229BE0[0];
    vu0_q side = D_00229BE0[1];
    vu0_q up = D_00229BE0[2];
    vu0_q at;

    side = vu0_scale_xyz(side, vu0_float_x(size));
    up = vu0_scale_xyz(up, vu0_float_x(size));
    at = vu0_resize_at(&ahead, -distance);
    at = vu0_add_xyz(at, *position);
    at = vu0_set_w(at, vu0_w_bits(0x3F800000));
    m[0] = ahead;
    m[1] = side;
    m[2] = up;
    m[3] = at;
}

/* The texture corners of the n-th kind of square. */
static __inline__ const void *corners(s32 n)
{
    return D_003D0030 + n * 0x20;
}

/* Draws a square that faces the camera: at a position moved towards it by a distance, in one color. */
void func_0047B110(vu0_q position, s32 color, f32 size, f32 distance)
{
    vu0_q m[4];
    s32 i;

    gs_set_blend_mode(&D_00221270, 0, 1, 1);
    copy_aligned(D_00221278, corners(3), 0x20);
    D_00221274[0] = color;
    D_00221274[1] = color;
    D_00221274[2] = color;
    D_00221274[3] = color;
    face_camera(&position, m, size, distance);
    for (i = 0; i < 4; i++) {
        place((vu0_q *)D_00221270 + i, D_003CFFF0[i], m);
    }
    draw_buffers_submit_quad(&D_00221270, 1);
}
