/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_04.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x370];
    vu0_q velocity;
    u8 pad380[0x720 - 0x380];
    f32 ground_height;
    u8 grounded_feet;
} Vars;
typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q axes[4];
} Moby;

s32 thruster_hip_joints[2] = {4, 5};
s32 thruster_leg_joints[2] = {6, 7};
extern vu0_q walker_foot_dust_points[];
vu0_q *walker_foot_dust_points_ptr = walker_foot_dust_points;
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern f32 rand_range(f32, f32);
extern void particle_spawn_drifting_puff(vu0_q *, f32, u8 *, s32, f32);

static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ s32 joint(const s32 *joints, s32 leg) {
    return joints[leg % 2];
}

/* Throws up dust under each foot that is on the ground, more often the faster the object moves. */
void walker_throw_foot_dust(Moby *moby) {
    Vars *vars = moby->vars;
    f32 chance;
    s32 i;

    if (!vars->grounded_feet) {
        return;
    }
    chance = 0.1f + length2(vars->velocity) * 1.5f;
    if (chance <= rand_range(0.0f, 1.0f)) {
        return;
    }
    for (i = 0; i < 4; i++) {
        const vu0_q *turn = moby->axes;
        if ((vars->grounded_feet >> i) & 1) {
            vu0_q point;
            f32 size;
            if (i < 2) {
                moby_joint_world_position(moby, joint(thruster_hip_joints, i), &point);
                size = rand_range(0.6f, 1.0f);
            } else {
                moby_joint_world_position(moby, thruster_leg_joints[i % 2], &point);
                point = vu0_turn_point(walker_foot_dust_points_ptr[i % 2], turn, point);
                size = rand_range(1.0f, 1.4f);
            }
            point = vu0_set_z(point, vu0_load_x(vars->ground_height));
            particle_spawn_drifting_puff(&point, size, 0, -1, 5250.0f);
        }
    }
}
