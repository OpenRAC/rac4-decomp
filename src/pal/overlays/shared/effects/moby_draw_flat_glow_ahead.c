/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xA0];
    vu0_q rows[3];
} Moby;

extern s32 draw_camera;
extern void draw_screen_warp_disc(void *, vu0_q *, s32, u32, u32, u32, u32, s32, s32, f32, f32);

/* A row made longer by the x lane of another vector in x, y and z. */
static __inline__ vu0_q add_x_xyz(vu0_q v, vu0_q x) {
    __asm__("vaddx.xyz %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* The glow's matrix: no width along x, y and z grown, the origin moved along the row that x had. */
static __inline__ void glow_matrix(vu0_q *out, const vu0_q *m, const vu0_q *at, f32 grow) {
    vu0_q x = m[0], y = m[1], z = m[2];
    vu0_q side, pos;

    side = vu0_scale_xyz(x, vu0_const_x(0));
    y = vu0_scale_xyz(y, vu0_const_x(0x40000000));
    y = add_x_xyz(y, vu0_float_x(grow * 1.75f));
    z = vu0_scale_xyz(z, vu0_const_x(0x3FA00000));
    z = add_x_xyz(z, vu0_float_x(grow));
    pos = vu0_scale_xyz(x, vu0_const_x(0x40133333));
    pos = vu0_add_xyz(pos, *at);
    out[0] = side;
    out[1] = y;
    out[2] = z;
    out[3] = pos;
}

/* Draws the glow around an object, larger and stronger with grow. */
void moby_draw_flat_glow_ahead(Moby *moby, f32 grow) {
    vu0_q matrix[4];

    glow_matrix(matrix, moby->rows, &moby->pos, grow);
    draw_screen_warp_disc(&draw_camera, matrix, 0x20, 0x808080, 0x7F808080, 0x80808080, 0x80808080, 0x4D, -1, grow * 0.5f + 0.25f, 0.0f);
}
