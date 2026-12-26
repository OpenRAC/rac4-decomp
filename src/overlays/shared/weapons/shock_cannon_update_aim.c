/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q f20, f30, f40;
} Rig;

typedef struct {
    vu0_q forward, side, up, muzzle_position;
    Rig *f40;
    u8 pad44[0x1C];
    vu0_q aim_direction;
} ShockCannonVars;

typedef struct {
    u8 pad0[0xAC];
    ShockCannonVars *pvars;
} Moby;

typedef struct {
    u8 pad0[0x590];
    vu0_q gun_basis;
    u8 pad5A0[0x20];
    vu0_q gun_forward;
    u8 pad5D0[0x1848 - 0x5D0];
    Moby *gun_target;
    u8 pad184C[0x1A80 - 0x184C];
    vu0_q aim_point;
    u8 pad1A90[0x1AE0 - 0x1A90];
    s32 view_mode;
    u8 pad1AE4[0x266D - 0x1AE4];
    u8 is_local;
    u8 pad266E[0x2CF0 - 0x266E];
    vu0_q view_camera_basis;
} Player;

extern vu0_q camera_basis[2];
extern void func_L01_005A3348(Moby *, vu0_q, vu0_q, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Returns the cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* Returns the dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Returns the squared length of a vector. */
static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Points the frame of a weapon from its muzzle at the target, the axis point or straight ahead. */
void shock_cannon_update_aim(Moby *moby, Player *hero, vu0_q muzzle) {
    ShockCannonVars *vars = moby->pvars;
    vu0_q dir, axis, flip;

    vars->muzzle_position = muzzle;
    if (hero->gun_target != NULL) {
        func_L01_005A3348(hero->gun_target, muzzle, hero->gun_forward, 1.0f);
        hero->gun_basis = hero->gun_forward;
        dir = hero->gun_basis;
    } else if (hero->is_local == 0) {
        hero->gun_forward = vars->aim_direction;
        hero->gun_basis = hero->gun_forward;
        dir = hero->gun_basis;
    } else {
        axis = hero->aim_point;

        if (length2(vu0_sub_xyz(axis, muzzle)) < 15.0f) {
            axis = vu0_add_xyz(camera_basis[-2], vu0_scale_xyz(camera_basis[0], vu0_const_x(0x40E00000)));
        }
        dir = unit_of(vu0_sub_xyz(axis, muzzle));
    }
    if (hero->view_mode == 0 || dot(hero->view_camera_basis, dir) <= 0.35f) {
        dir = vars->f40->f20;
    }
    vars->forward = dir;
    axis = unit_of(cross(dir, vars->f40->f40));
    flip = vu0_const_x(0xBF800000);
    axis = vu0_scale_xyz(axis, flip);
    vars->side = axis;
    vars->up = vu0_scale_xyz(unit_of(cross(axis, vars->forward)), flip);
}
