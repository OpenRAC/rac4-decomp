/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xA0];
    vu0_q basis[3];
} Moby;

extern s32 draw_camera[2];
extern void draw_screen_warp_disc(void *, vu0_q *, s32, f32, f32, s32, s32, s32, s32, s32, s32);

/* Adds the x of a second vector to the x, y and z of the first. */
static __inline__ vu0_q add_x_xyz(vu0_q v, vu0_q x) {
    __asm__("vaddx.xyz %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Loads the three axes of a matrix. */
static __inline__ void get_rows(vu0_q *basis, vu0_q *x, vu0_q *y, vu0_q *z) {
    *x = basis[0];
    *y = basis[1];
    *z = basis[2];
}

/* Draws a flat glow in front of an object that grows and brightens with its strength. */
void moby_draw_flat_glow_ahead(Moby *moby, f32 strength) {
    vu0_q m[4];
    vu0_q *rows = m;
    vu0_q side, front, up, back;

    get_rows(moby->basis, &side, &front, &up);
    back = side;
    side = vu0_scale_xyz(side, vu0_const_x(0));
    front = vu0_scale_xyz(front, vu0_const_x(0x40000000));
    front = add_x_xyz(front, vu0_float_x(strength * 1.75f));
    up = vu0_scale_xyz(up, vu0_const_x(0x3FA00000));
    up = add_x_xyz(up, vu0_float_x(strength));
    back = vu0_scale_xyz(back, vu0_const_x(0x40133333));
    back = vu0_add_xyz(back, moby->pos);
    rows[0] = side;
    rows[1] = front;
    rows[2] = up;
    rows[3] = back;
    draw_screen_warp_disc(draw_camera, m, 0x20, strength * 0.5f + 0.25f, 0.0f, 0x808080, 0x7F808080, 0x80808080, 0x80808080, 0x4D, -1);
}
