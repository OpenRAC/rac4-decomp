/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x50];
    f32 f70;
    u8 pad74[0x4C];
    vu0_q basis[3];
} Moby;

typedef struct {
    f32 x, y, z;
} Point;

extern Point D_0039D590[4];
extern s32 rand_below(s32);
extern void func_L10_003ED9C8(Moby *, vu0_q, vu0_q, f32, f32, f32, f32, f32, f32, s32, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Now and then starts a puff at each of the moby's four vents, two along its side and two along its up axis. */
void func_L10_003EDC08(Moby *moby) {
    if (rand_below(15) == 0) {
        const vu0_q *m = moby->basis;
        f32 size = moby->f70;
        vu0_q dir = m[1];
        vu0_q position = vu0_add_xyz(vu0_turn_xyz(vu0_scale_xyz(join(vu0_load_xy(D_0039D590[0].x, D_0039D590[0].y), vu0_load_z(D_0039D590[0].z)), vu0_float_x(size)), m), moby->position);
        func_L10_003ED9C8(moby, position, dir, size * 45.0f, 0.0f, 0.0f, 0.0f, 0.1f, 1.0f, 1, 1);
    }
    if (rand_below(15) == 0) {
        const vu0_q *m = moby->basis;
        f32 size = moby->f70;
        vu0_q dir = m[1];
        vu0_q position = vu0_add_xyz(vu0_turn_xyz(vu0_scale_xyz(join(vu0_load_xy(D_0039D590[3].x, D_0039D590[3].y), vu0_load_z(D_0039D590[3].z)), vu0_float_x(size)), m), moby->position);
        func_L10_003ED9C8(moby, position, dir, size * 45.0f, 0.0f, 0.0f, 0.0f, 0.1f, 1.0f, 1, 1);
    }
    if (rand_below(15) == 0) {
        const vu0_q *m = moby->basis;
        f32 size = moby->f70;
        vu0_q dir = m[2];
        vu0_q position = vu0_add_xyz(vu0_turn_xyz(vu0_scale_xyz(join(vu0_load_xy(D_0039D590[1].x, D_0039D590[1].y), vu0_load_z(D_0039D590[1].z)), vu0_float_x(size)), m), moby->position);
        dir = vu0_add_y(dir, vu0_const_x(0xBEB33333));
        func_L10_003ED9C8(moby, position, dir, size * 45.0f, 0.45f, 0.45f, 0.15f, 0.25f, 1.0f, 1, 0);
    }
    if (rand_below(15) == 0) {
        const vu0_q *m = moby->basis;
        f32 size = moby->f70;
        vu0_q position = vu0_add_xyz(vu0_turn_xyz(vu0_scale_xyz(join(vu0_load_xy(D_0039D590[2].x, D_0039D590[2].y), vu0_load_z(D_0039D590[2].z)), vu0_float_x(size)), m), moby->position);
        func_L10_003ED9C8(moby, position, m[2], size * 45.0f, 0.45f, 0.45f, 0.15f, 0.25f, 1.0f, 1, 0);
    }
}
