/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 f00;
    u8 active;
    u8 pad02[0xE];
    vu0_q rotation;
    vu0_q scale;
    vu0_q offset;
    f32 angle[4];
    f32 speed[4];
    f32 target[4];
    vu0_q position;
    vu0_q velocity;
    vu0_q goal;
    s16 joint;
    s16 part;
    f32 stiffness;
    f32 damping;
    f32 size;
} Spring;

typedef struct {
    u8 pad0000[0x25C4];
    f32 time_scale;
} Hero;

extern void moby_add_joint_modifier(void *, s32, Spring *);
extern void moby_remove_joint_modifier(void *, Spring *);
extern f32 angle_spring_step(f32 *, f32, f32 *, f32, f32, f32, s32);
extern vu0_q vector_spring_toward_position(vu0_q *, vu0_q *, vu0_q *, f32, f32, f32);
extern s32 vector_all_xyz_below(vu0_q, f32);
extern s32 vector_all_xyz_above(vu0_q, f32);
extern void *func_L00_006ACA48(Hero *, s32);
extern f32 hero_motion_rate_scale;

static __inline__ s32 near_xyz(vu0_q a, vu0_q b) {
    s32 flags;

    __asm__("vsubx.xyz %1, %1, %2x\n\t"
            "vabs.xyz %1, %1\n\t"
            "vsubx.xyz $vf0, %1, %2x\n\t"
            "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\t"
            "cfc2.ni %0, $vi17"
            : "=r"(flags), "=j"(a)
            : "j"(b), "1"(a));
    return ((flags | (flags >> 4)) & 0xE) == 0xE;
}

static __inline__ s32 at_rest(Spring *spring) {
    s32 r = 0;

    if (spring->target[0] == 0.0f && spring->target[1] == 0.0f && spring->target[2] == 0.0f
        && near_xyz(spring->goal, vu0_const_x(0)) && vector_all_xyz_below(spring->position, 0.003f)
        && vector_all_xyz_above(spring->position, -0.003f) && spring->size == 1.0f && fabs_asm(spring->angle[0]) < 0.005f
        && fabs_asm(spring->angle[1]) < 0.005f && fabs_asm(spring->angle[2]) < 0.005f) {
        r = 1;
    }
    return r;
}

static __inline__ vu0_q make(f32 x, f32 y, f32 z, f32 w) {
    return vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

static __inline__ vu0_q euler_quat(const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q a, b, c;
    f32 sx, cx, sy, cy, sz, cz;
    f32 sxcz, cxsz, cxcz, sxsz;

    a = vu0_call_c60(angle[0] * 0.5f, vf15);
    b = vu0_call_c60(angle[1] * 0.5f, vf15);
    c = vu0_call_c60(angle[2] * 0.5f, vf15);
    vu0_lanes_xy(a, sc);
    sx = sc[0];
    cx = sc[1];
    vu0_lanes_xy(b, sc);
    sy = sc[0];
    cy = sc[1];
    vu0_lanes_xy(c, sc);
    sz = sc[0];
    cz = sc[1];
    cxsz = cx * sz;
    sxcz = sx * cz;
    cxcz = cx * cz;
    sxsz = sx * sz;
    return make(cy * sxcz - sy * cxsz, cy * sxsz + sy * cxcz, cy * cxsz - sy * sxcz, -(cy * cxcz + sy * sxsz));
}

static __inline__ vu0_q uniform(f32 size) {
    vu0_q xy = vu0_quad_floats(size, size);

    return vu0_join(xy, vu0_pair_mixed(size, 0.0f));
}

/* Moves one joint spring of the hero towards its goal and gives the joint its turn, size and offset, or takes the
 * spring off the joint once it is at rest. Then clears the goal for the next step. */
void hero_update_joint_spring(Hero *hero, Spring *spring) {
    void *moby = func_L00_006ACA48(hero, spring->part);

    if (moby != 0) {
        u8 rest = at_rest(spring);

        if (rest) {
            if (spring->active) {
                moby_remove_joint_modifier(moby, spring);
            }
        } else {
            f32 *angle = spring->angle;

            angle_spring_step(&angle[0], spring->target[0], &spring->speed[0], spring->stiffness * hero_motion_rate_scale * hero->time_scale, spring->damping * hero_motion_rate_scale * hero->time_scale, 0.0f, 2);
            angle_spring_step(&spring->angle[1], spring->target[1], &spring->speed[1], spring->stiffness * hero_motion_rate_scale * hero->time_scale, spring->damping * hero_motion_rate_scale * hero->time_scale, 0.0f, 2);
            angle_spring_step(&spring->angle[2], spring->target[2], &spring->speed[2], spring->stiffness * hero_motion_rate_scale * hero->time_scale, spring->damping * hero_motion_rate_scale * hero->time_scale, 0.0f, 2);
            vector_spring_toward_position(&spring->position, &spring->goal, &spring->velocity, spring->stiffness, spring->damping, 0.0f);
            if (spring->active == 0) {
                moby_add_joint_modifier(moby, spring->joint, spring);
            }
            spring->rotation = euler_quat(angle);
            spring->scale = vu0_set_xyz(spring->scale, uniform(spring->size));
            spring->offset = spring->position;
        }
        qzero_f4(&spring->goal);
        spring->size = 1.0f;
        qzero_f4(spring->target);
    }
}
