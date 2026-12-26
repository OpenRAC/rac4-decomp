/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    f32 angle[4];
    u8 padC0[0x19B0 - 0xC0];
    f32 yaw;
    u8 pad19B4[0x19D0 - 0x19B4];
    f32 pitch;
    u8 pad19D4[0x1A60 - 0x19D4];
    vu0_q aim;
} Player;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Target;

typedef struct {
    u8 pad00[0x34];
    f32 angle;
    f32 speed;
    u8 pad3C[0x44 - 0x3C];
    Target *target;
    Player *player;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern f32 math_atan2_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 angle_approach_accel_pal(f32 *pos, f32 target, f32 *vel, f32 step, f32 accel, f32 maxSpeed, s32 mode);
extern Player *func_L00_00508A18(void);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The rotation matrix of three angles. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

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
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* The length of a vector in the plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The player who aims, the one of func_L00_00508A18 if none is set. */
static __inline__ Player *aiming_player(const Vars *vars) {
    Player *player = vars->player;

    if (player == NULL) {
        player = func_L00_00508A18();
    }
    return player;
}

/* The yaw from the player to the target. */
static __inline__ f32 yaw_to_target(const Vars *vars) {
    Target *target = vars->target;
    Player *player = aiming_player(vars);
    vu0_q to = target->position;
    vu0_q from = player->position;

    return math_atan2_pal(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* The pitch from the player to the target. Not through aiming_player: its result would be a second variable here (16 bytes less). */
static __inline__ f32 pitch_to_target(const Vars *vars) {
    Target *target = vars->target;
    Player *player = vars->player;
    f32 distance;

    if (player == NULL) {
        player = func_L00_00508A18();
    }
    distance = length_xy(vu0_sub_xyz(player->position, target->position));
    return -math_atan2_pal(distance, vu0_lane_z(target->position) - vu0_lane_z(player->position));
}

/* Turns the player's aim one step towards the target, in yaw or (up) in pitch. Returns 1 when it points there or there is no target. */
s32 lesson_turn_player_view_to_target(Moby *moby, s32 up) {
    Vars *vars = moby->vars;

    if (vars->target == NULL) {
        return 1;
    }
    if (!up) {
        vars->angle = vars->player->yaw;
        if (angle_distance(yaw_to_target(vars), vars->angle) < 0.01f) {
            return 1;
        }
        angle_approach_accel_pal(&vars->angle, yaw_to_target(vars), &vars->speed, 0.0050265486f, 0.0050265486f, 0.18849558f, 0);
        {
            vu0_q m[4];
            f32 angle[4];

            *(vu0_q *)angle = *(vu0_q *)vars->player->angle;
            angle[2] = vars->angle;
            euler_basis(m, angle);
            m[3] = vu0_vf0;
            vars->player->aim = m[0];
            vars->player->yaw = vars->angle;
            return angle_distance(yaw_to_target(vars), vars->angle) < 0.01f;
        }
    } else {
        vars->angle = vars->player->pitch;
        if (angle_distance(pitch_to_target(vars), vars->angle) < 0.01f) {
            return 1;
        }
        angle_approach_accel_pal(&vars->angle, pitch_to_target(vars), &vars->speed, 0.0050265486f, 0.0050265486f, 0.18849558f, 0);
        {
            vu0_q m[4];
            f32 angle[4];

            *(vu0_q *)angle = *(vu0_q *)vars->player->angle;
            angle[1] = vars->angle;
            euler_basis(m, angle);
            m[3] = vu0_vf0;
            vars->player->aim = m[0];
            vars->player->pitch = vars->angle;
            return angle_distance(pitch_to_target(vars), vars->angle) < 0.01f;
        }
    }
}
