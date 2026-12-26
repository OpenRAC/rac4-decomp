/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"

typedef struct {
    u8 pad00[0x20];
    vu0_q way;
    u8 pad30[0x10];
    vu0_q goal;
    u8 pad50[4];
    s32 target;
    u8 pad58[8];
    f32 speed;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad00[0x1C];
    s32 surface;
    vu0_q point;
} Hit;

extern Hit collision_hit;
extern void moby_set_state(Moby *, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern f32 ballistic_launch_speed(vu0_q, vu0_q, f32 *, f32, f32);

/* z raised to at least x of another vector. */
static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Starts a leap to a goal, which is lifted to the ground there, and sets the way with its climb held within a half. */
void func_L15_004CC478(Moby *moby, vu0_q *goal, s32 target, f32 speed) {
    Vars *vars = moby->vars;
    vu0_q from, to, way;
    f32 climb, limit;

    moby_set_state(moby, 3, -1);
    from = *goal;
    to = *goal;
    from = vu0_add_z(from, vu0_const_x(0x40800000));
    to = vu0_sub_z(to, vu0_const_x(0x41000000));
    if (coll_test_line(&from, &to, 0, moby, 0) && collision_hit.surface >= 0) {
        *goal = max_z(*goal, vu0_float_x(vu0_lane_z(collision_hit.point)));
    }
    vars->goal = *goal;
    vars->target = target;
    vars->goal = vu0_add_z(vars->goal, vu0_const_x(0x3D4CCCCD));
    way = vu0_sub_xyz(*goal, moby->position);
    vars->way = vu0_resize_copy(way, 0.6666667f);
    climb = ballistic_launch_speed(moby->position, *goal, 0, 0.6666667f, -0.004166667f);
    limit = 0.5f;
    climb = limit < climb ? limit : climb;
    climb = -limit > climb ? -limit : climb;
    vars->speed = speed;
    vars->way = vu0_set_z(vars->way, vu0_float_x(climb));
}
