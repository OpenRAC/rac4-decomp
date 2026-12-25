/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x28A];
    u8 f28A;
    u8 pad28B[0x5FC - 0x28B];
    f32 hit_radius;
} Type1;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Type1 *fAC;
} Type2;

extern void moby_joint_world_position(Type2 *, s32, vu0_q *);
extern void moby_damage_sphere(void *, vu0_q, s32, s32, f32, f32, f32, s32, s32);

static __inline__ vu0_q offset_from(const vu0_q *from, const vu0_q *to) {
    vu0_q start = *from;

    return vu0_sub_xyz(*to, start);
}

/* Damages everything in a sphere at the moby's first joint, then again at a point moved from
   there towards the moby's position. */
void func_L01_004B8228(Type2 *moby) {
    Type1 *pvars = moby->fAC;
    vu0_q center;
    vu0_q direction;

    moby_joint_world_position(moby, 0, &center);
    moby_damage_sphere(moby, center, 0x801, 0, pvars->hit_radius * 1.5f, pvars->f28A, 2.0f, 1, 0);
    direction = vu0_set_z(offset_from(&center, &moby->f10), vu0_const_x(0));
    direction = vu0_resize_xy(&direction, pvars->hit_radius * 3.0f);
    center = vu0_add_xyz(center, direction);
    moby_damage_sphere(moby, center, 0x801, 0, pvars->hit_radius * 1.5f, pvars->f28A, 2.0f, 1, 0);
}
