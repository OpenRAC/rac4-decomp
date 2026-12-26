/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0xC];
    f32 fC;
} PickupModelClass;

typedef struct {
    s32 weapon;
    PickupModelClass *model;
    u8 pad08[0x18];
    vu0_q velocity;
} PickupFallVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    PickupFallVars *vars;
} Moby;

extern vu0_q D_00242370;
extern vu0_q coll_normal;

extern s32 coll_sphere_push(vu0_q *, f32, s32, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Moves a falling object one step: it stops on flat ground (1) and bounces off a slope. */
s32 weapon_pickup_fall_step(Moby *moby) {
    PickupFallVars *vars = moby->vars;
    f32 radius;
    vu0_q position, centre, next;

    vars->velocity = vu0_add_z(vars->velocity, vu0_const_x(0xBB326750));
    radius = vars->model->fC * 0.0009765625f;
    next = vu0_add_xyz(moby->position, vars->velocity);
    position = vu0_to_quad(next);
    centre = position;
    centre = vu0_add_z(next, vu0_float_x(radius));
    if (coll_sphere_push(&centre, radius, 0x1022, 0)) {
        vu0_q normal = unit_of(coll_normal);
        f32 speed;

        moby->position = D_00242370;
        moby->position = vu0_sub_z(moby->position, vu0_float_x(radius));
        if (vec_z(normal) > 0.70710677f) {
            return 1;
        }
        speed = dot(vars->velocity, normal);
        if (speed < 0.0f) {
            vu0_q bounce = vu0_resize_at(&normal, speed * -1.3f);

            vars->velocity = vu0_add_xyz(vars->velocity, bounce);
        }
    } else {
        moby->position = position;
    }
    return 0;
}
