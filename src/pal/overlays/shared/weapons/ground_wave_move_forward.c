/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q last;
    u8 pad10[8];
    f32 ground;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[4];
} Moby;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_00474368(void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);

/* The point that lies k times the up axis over a point. */
static __inline__ vu0_q above(vu0_q p, const vu0_q *basis, vu0_q k) {
    return vu0_add_xyz(p, vu0_scale_xyz(basis[2], k));
}

/* Moves an object 1.2 units forward along the ground; it stops when something is in its way or the ground makes a step. */
void ground_wave_move_forward(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q from, to;
    vu0_q step = vu0_const_x(0x3F99999A);
    vu0_q one = vu0_const_x(0x3F800000);
    f32 ground;

    vars->last = moby->pos;
    moby->pos = vu0_add_xyz(moby->pos, vu0_scale_xyz(moby->basis[0], step));
    from = above(vars->last, moby->basis, one);
    to = above(moby->pos, moby->basis, one);
    if (coll_test_line(&from, &to, 2, 0, 0)) {
        func_00474368(moby, 1, -1);
    }
    ground = collision_ground_height(moby->pos, 0, 0, 0.5f, 32.0f);
    if (fabs_asm(ground - vars->ground) > 0.6667f) {
        func_00474368(moby, 1, -1);
    } else {
        moby->pos = vu0_set_z(moby->pos, vu0_float_x(ground));
    }
    vars->ground = ground;
}
