/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct Classes {
    s32 id[4];
} Classes;

typedef struct Moby Moby;
typedef struct Vars {
    u8 pad0[0x10];
    vu0_q f10;
    vu0_q f20;
    vu0_q f30;
    u8 pad40[0xC];
    s16 f4C;
    u8 pad4E[6];
    s32 f54;
    u8 pad58[4];
    s32 f5C;
    s32 f60;
    Moby *f64;
    u8 pad68[0x38];
    s32 fA0;
    s32 fA4;
} Vars;
struct Moby {
    vu0_q f0;
    vu0_q pos;
    u8 f20;
    u8 pad21[0x8B];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0;
};

extern u8 D_002202D0;
extern Classes D_00221930;
extern u8 D_002239D0[8];
f32 D_00221910 = 15.0f;
void func_004EA1C8(vu0_q *, vu0_q *, s32);
void moby_joint_world_position(Moby *, s32, vu0_q *);
Moby *target_find_aim(vu0_q, vu0_q, f32, f32, f32, vu0_q *, s32, s32, s32, f32, f32, s32, Classes *, s32, s32, s32, s32);
void matrix_get_euler_angles(vu0_q *, f32 *);
f32 rand_range_signed(f32, f32);
f32 angle_add(f32, f32);
f32 rand_range(f32, f32);
vu0_q vector_from_angles(void *, f32, f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The rows of a matrix that looks along a direction. */
static __inline__ void look_along(vu0_q *m, vu0_q dir, vu0_q pos) {
    vu0_q up[1];
    vu0_q side;

    up[0] = vu0_rotated_axis();
    side = unit_of(vu0_cross_xyz(dir, up[0], dir));
    m[0] = dir;
    m[1] = side;
    m[2] = vu0_cross_xyz(side, dir, side);
    /* FAKEMATCH: the first row once more. Reload drops this store of the same value; until then it gives the store above a
     * dependent in the first scheduler, which puts it in front of the store of m[3] as on the disc. */
    m[0] = dir;
    m[3] = pos;
}

/* Looks for a target in front of a turret's barrel, and without one picks the next direction to sweep to. */
void func_L01_0046F8D0(Moby *moby) {
    Vars *vars = moby->fAC;
    vu0_q up;
    vu0_q muzzle;
    vu0_q hit;

    func_004EA1C8(&moby->pos, &up, vars->fA0);
    moby_joint_world_position(moby, 0, &muzzle);
    if (vars->f64 == 0) {
        Classes skip = D_00221930;

        if (D_002202D0 != 0) {
            vars->f64 = target_find_aim(muzzle, moby->fC0, 6.2831855f, 6.2831855f, 35.0f, &hit, 0, 0, 0, 0.0f, 0.0f, 0, &skip, 1, -1, 0, 0);
        } else if (vars->fA4 != 0) {
            vars->f64 = target_find_aim(muzzle, moby->fC0, 6.2831855f, 6.2831855f, 25.0f, &hit, 0, 0, 0, 0.0f, 0.0f, 0, &skip, 1, -1, 0, 0);
        } else {
            vars->f64 = target_find_aim(muzzle, moby->fC0, 6.2831855f, 6.2831855f, D_00221910, &hit, 0, 0, 0, 0.0f, 0.0f, 0, &skip, 1, -1, 0, 0);
        }
        if (vars->f64 != 0) {
            moby->f20 = 4;
            vars->f5C = 0;
        }
    }
    if (vars->f4C != 0 || vars->f64 != 0) {
        if (vars->f64 == 0) {
            f32 angles[4];
            vu0_q matrix[4];
            f32 yaw, pitch;

            look_along(matrix, vars->f30, vu0_zero_r());
            matrix_get_euler_angles(matrix, angles);
            yaw = angle_add(angles[2], rand_range_signed(0.7853982f, 1.5707964f));
            pitch = rand_range(-0.1f, 0.45f);
            vars->f20 = vector_from_angles(D_002239D0, 1.0f, yaw, pitch);
        }
        vars->f4C = 0;
        vars->f54 = 0;
        vars->f10 = vars->f30;
    }
}
