/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0000[0xA0];
    vu0_q position;
    vu0_q angle;
    u8 pad00C0[0x19B0 - 0xC0];
    f32 yaw;
    u8 pad19B4[0x19D0 - 0x19B4];
    f32 pitch;
    u8 pad19D4[0x1A60 - 0x19D4];
    vu0_q look;
} Player;

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x34];
    f32 angle;
    f32 speed;
    u8 pad3C[8];
    Moby *target;
    Player *player;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
};

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 angle_approach_accel(f32 *, f32 *, s32, f32, f32, f32, f32);
extern Player *func_L00_00508518(void);

/* The length of a vector on the ground. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The matrix of a rotation given by its angles. */
static __inline__ void euler_basis(vu0_q *basis, const f32 *angle) {
    f32 sc[2];
    vu0_q lanes, xy;
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    xy = vu0_quad_floats(cy * cz, cy * sz);
    basis[0] = vu0_join(xy, vu0_z_and_zero(-sy));
    xy = vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz);
    basis[1] = vu0_join(xy, vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    basis[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
    vu0_store_unit(&basis[3]);
}

/* The heading from the player to the target. */
static __inline__ f32 yaw_to_target(Vars *vars) {
    Moby *target = vars->target;
    Player *player = vars->player;
    vu0_q to, from;

    if (player == NULL) player = func_L00_00508518();
    to = target->position;
    from = player->position;
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* The pitch from the player to the target. */
static __inline__ f32 pitch_to_target(Vars *vars) {
    Moby *target = vars->target;
    Player *player = vars->player;

    if (player == NULL) player = func_L00_00508518();
    return -math_atan2(flat_length(vu0_sub_xyz(player->position, target->position)),
                          vu0_lane_z(target->position) - vu0_lane_z(player->position));
}

/* Turns the player's view towards the target of the script, by heading or by pitch; says whether it points there. */
s32 lesson_turn_player_view_to_target(Moby *moby, s32 axis) {
    Vars *vars = moby->vars;

    if (vars->target == NULL) return 1;
    if (axis == 0) {
        vars->angle = vars->player->yaw;
        if (angle_distance(yaw_to_target(vars), vars->angle) < 0.01f) return 1;
        {
            f32 *angle = &vars->angle;
            f32 target = yaw_to_target(vars);

            angle_approach_accel(angle, &vars->speed, 0, target, 0.0034906587f, 0.0034906587f, 0.15707964f);
        }
        {
            vu0_q basis[4];
            Vec angle;

            angle.q = vars->player->angle;
            angle.f[2] = vars->angle;
            euler_basis(basis, angle.f);
            vars->player->look = basis[0];
            vars->player->yaw = vars->angle;
            return angle_distance(yaw_to_target(vars), vars->angle) < 0.01f;
        }
    } else {
        vars->angle = vars->player->pitch;
        if (angle_distance(pitch_to_target(vars), vars->angle) < 0.01f) return 1;
        {
            f32 *angle = &vars->angle;
            f32 target = pitch_to_target(vars);

            angle_approach_accel(angle, &vars->speed, 0, target, 0.0034906587f, 0.0034906587f, 0.15707964f);
        }
        {
            vu0_q basis[4];
            Vec angle;

            angle.q = vars->player->angle;
            angle.f[1] = vars->angle;
            euler_basis(basis, angle.f);
            vars->player->look = basis[0];
            vars->player->pitch = vars->angle;
            return angle_distance(pitch_to_target(vars), vars->angle) < 0.01f;
        }
    }
}
