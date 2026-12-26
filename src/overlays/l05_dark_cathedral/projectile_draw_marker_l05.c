/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct { u8 pad0[0x10]; vu0_q position; } Moby;

extern s32 draw_camera;
extern void tube_draw(s32 *, vu0_q *, s32, s32, s32, s32, f32);

/* Draws the moby's marker at half size, upright at its position. */
void projectile_draw_marker_l05(Moby *moby) {
    vu0_q matrix[5];
    vu0_q zero, x, y, z;

    __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
    matrix[4] = zero;
    vu0_store_unit(&matrix[3]);
    z = vu0_rotate_lanes(vu0_set_w(zero, vu0_w_const(0x3F00)));
    y = vu0_rotate_lanes(z);
    x = vu0_rotate_lanes(y);
    matrix[2] = z;
    matrix[1] = y;
    matrix[0] = x;
    matrix[3] = moby->position;
    tube_draw(&draw_camera, matrix, 0x16, 0x80808080, 10, 0, 0.0f);
}
