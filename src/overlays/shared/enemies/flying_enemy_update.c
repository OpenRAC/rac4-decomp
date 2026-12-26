/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[4];
    s32 flags;
} FlyingEnemyMotionVars;

/* The part that moves the object. */
typedef struct {
    u8 pad0[0x48];
    s32 area;
    u8 pad4C[0x5C - 0x4C];
    Moby *attached_moby;
    u8 pad60[0xBC - 0x60];
    f32 speed;
    u8 padC0[0xDC - 0xC0];
    f32 turn_speed;
    u8 padE0[0x10A - 0xE0];
    u8 path_point;
    u8 path_last;
    s32 *path;
    u8 pad110[0x10];
    vu0_q velocity;
    u8 pad130[0x1B0 - 0x130];
} FlyingEnemyMover;

typedef struct {
    u8 pad0[0x44];
    u16 body_debris;
    s16 attached_debris;
} FlyingEnemyDebris;

typedef struct {
    u8 pad0[0x50];
    FlyingEnemyMover f50;
    FlyingEnemyDebris f200;
    u8 pad248[0x310 - 0x248];
    vu0_q aim_point;
    Moby *target;
    u8 pad324[0x3C0 - 0x324];
    s32 encounter;
    u8 pad3C4[0x418 - 0x3C4];
    s32 intro_path;
    s32 spot_group;
    u8 pad420[0x5D0 - 0x420];
    vu0_q f5D0;
    vu0_q f5E0;
    vu0_q goal;
    vu0_q wander_center;
    u8 pad610[0x61C - 0x610];
    s32 sound_handle;
    s16 timer;
    u8 pad622[0x632 - 0x622];
    u8 intro_done;
    u8 saved_update_distance;
} FlyingEnemyVars;

struct Moby {
    f32 f0[4];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 update_distance;
    u8 pad31[3];
    u16 mode_flags;
    u8 pad36[0x6A - 0x36];
    u16 state_timer;
    u8 pad6C[0xAC - 0x6C];
    FlyingEnemyVars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 entered;
    u8 padBF;
    vu0_q basis[3];
};

extern s32 D_00222B50[2];
extern s32 D_002239D0;
extern s32 *level_splines[];

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 timer_tick_short(s16 *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern FlyingEnemyMotionVars *moby_get_motion_vars(void *);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern s32 area_contains_point(vu0_q, s32);
extern s32 moby_start_action(Moby *, s32, s32 (*)(Moby *, s32), s32, s32, s32, f32);
extern s32 moby_get_action(Moby *);
extern s32 moby_get_jump_state(Moby *);
extern s32 moby_motion_collide(Moby *, FlyingEnemyMover *, s32);
extern s32 moby_motion_update(Moby *);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void matrix_make_rotation_z(vu0_q *, f32);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern void moby_drift_move_to_point(Moby *, vu0_q, vu0_q, f32);
extern void moby_drift_hover_in_place(Moby *);
extern s32 moby_drift_follow_path(Moby *, s32, f32);
extern void flying_enemy_retire(Moby *, s32);
extern void flying_enemy_fire_barrels(Moby *);
extern s32 flying_enemy_fire_anim_callback(Moby *, s32);
extern void moby_spawn_tumble_smoke(Moby *);
extern s32 encounter_request_reinforcement(s32, void *, s32);
extern s32 encounter_refund_reinforcement(Moby *);
extern vu0_q moby_group_find_second_best_spot(Moby *, s32);
extern void moby_turn_toward_point(Moby *, vu0_q);
extern u8 func_L01_005B4F70(Moby *, s32);
extern u8 path_find_nearest_point(vu0_q, s32 *, s32);
extern f32 difficulty_scale_value(f32);
extern vu0_q projectile_lead_target(Moby *, void *, vu0_q, f32, f32);

/* Whether this is the first run of the current state. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->entered ^ 1) & 1) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The square of the distance of two points in x and y. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sub_xyz(a, b);

    sum = vu0_mul(sum, sum);
    sum = vu0_sum_xy(sum);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Whether a point is under a height. */
static __inline__ s32 is_below(vu0_q point, f32 height, f32 ground) {
    return vec_z(point) - height < ground;
}

/* Turns the aim to the target at a speed. */
static __inline__ vu0_q track(Moby *moby, FlyingEnemyVars *vars, f32 speed) {
    f32 step = difficulty_scale_value(speed);

    return projectile_lead_target(moby, vars->target, vu0_pack(vu0_xy_zero(), vu0_zw_const(0)), step, 0.0f);
}

/* A row of a matrix. */
static __inline__ vu0_q row_of(f32 x, f32 y, f32 z) {
    vu0_q xy = vu0_quad_floats(x, y);

    return vu0_join(xy, vu0_z_and_zero(z));
}

/* The matrix of a turn round an axis. */
static __inline__ void spin_matrix(vu0_q *m, vu0_q axis, f32 angle) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes;
    f32 x, y, z, s, c;
    f32 k, xy, xz, yz, xs, ys, zs;

    lanes = vu0_call_c60(angle, vf15);
    pair[0] = s = vec_x(lanes);
    pair[1] = c = vec_x(__builtin_prot3w(lanes));
    x = vec_x(axis);
    y = vec_y(axis);
    z = vec_z(axis);
    m[0] = row_of(x * x + (1.0f - x * x) * c, x * y * (1.0f - c) + z * s, x * z * (1.0f - c) - y * s);
    m[1] = row_of(x * y * (1.0f - c) - z * s, y * y + (1.0f - y * y) * c, y * z * (1.0f - c) + x * s);
    m[2] = row_of(x * z * (1.0f - c) + y * s, y * z * (1.0f - c) - x * s, z * z + (1.0f - z * z) * c);
}

/* Turns the three rows of a matrix by another one. */
static __inline__ void turn_rows(vu0_q *m, const vu0_q *by) {
    vu0_q x = by[0], y = by[1], z = by[2];
    vu0_q a = m[0], b = m[1], c = m[2];
    s32 acc;

    m[0] = vu0_turn_row(a, x, y, z, acc);
    m[1] = vu0_turn_row(b, x, y, z, acc);
    m[2] = vu0_turn_row(c, x, y, z, acc);
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a > b ? b : a;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

/* Updates a flying enemy: it waits, wanders, follows its path, looks for a place near its target and fires from there;
 * shot down, it tumbles along until it hits something or its time is up, and blows up. center is read before it is set, as on
 * the disc: only its w is left. */
void flying_enemy_update(Moby *moby) {
    FlyingEnemyVars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        break;
    case 1:
        if (entered(moby)) {
            vars->timer = rand_int(250, 650);
            func_L01_005B4F70(moby, 0);
        }
        vars->goal = moby->position;
        moby_drift_hover_in_place(moby);
        if (moby_get_action(moby) == 0 && timer_tick_short(&vars->timer)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (entered(moby)) {
            f32 far = rand_range(0.0f, 6.0f);

            vu0_q offset = vector_level_from_angle(&D_002239D0, far, rand_range(-3.1415927f, 3.1415927f));

            vars->goal = vu0_add_xyz(vars->wander_center, offset);
        }
        moby_drift_move_to_point(moby, vars->goal, vars->goal, 0.10000001f);
        if ((moby_get_motion_vars(moby)->flags & 4) || (moby_get_motion_vars(moby)->flags & 0x200) || (moby_get_motion_vars(moby)->flags & 0x400)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        if (entered(moby)) {
            if (vars->intro_path >= 0) {
                FlyingEnemyMover *mover = &vars->f50;
                s32 *path = level_splines[vars->intro_path];

                mover->path = path;
                mover->path_point = path_find_nearest_point(moby->position, path, 1);
                mover->path_last = *(u8 *)path - 1;
            }
        }
        if (moby_drift_follow_path(moby, vars->intro_path, 0.23333335f) || (moby_get_motion_vars(moby)->flags & 0x200) || (moby_get_motion_vars(moby)->flags & 0x400)) {
            vars->wander_center = moby->position;
            vars->intro_done = 1;
            moby_set_state(moby, 5, 2);
        }
        break;
    case 4: {
        s32 near;

        if (entered(moby)) {
            if (vars->spot_group >= 0) {
                vars->goal = moby_group_find_second_best_spot(moby, vars->spot_group);
            } else {
                s32 found = 0;
                s32 i;

                if (vars->f50.area >= 0) {
                    vu0_q place = vu0_sub_xyz(moby->position, vu0_scale_xyz(vars->f5E0, vu0_float_x(vec_w(vars->f5E0))));

                    if (area_contains_point(place, vars->f50.area) == 0) {
                        vu0_q gap = vu0_sub_xyz(vars->f5D0, place);
                        f32 far = length(gap);

                        if (far < 15.0f) {
                            vars->goal = vars->f5D0;
                        } else {
                            vars->goal = vu0_add_xyz(vu0_resize_at_slot(&gap, 1.0f / far), place);
                        }
                        found = 1;
                    }
                }
                for (i = 0; !found && i < 5; i++) {
                    f32 far = lerp_float(15.0f, 20.0f, rand_range(0.0f, 1.0f));
                    f32 turn = math_atan2(vec_x(moby->position) - vec_x(vars->aim_point), vec_y(moby->position) - vec_y(vars->aim_point));
                    vu0_q offset;
                    f32 ground;

                    turn = angle_add(turn, rand_range(-0.5235988f, 0.5235988f));
                    offset = vector_level_from_angle(&D_002239D0, far, turn);
                    ground = collision_ground_height(offset, 0, 0, 0.5f, 32.0f);
                    if ((u8)is_below(offset, 3.0f, ground)) {
                        offset = vu0_set_z(offset, vu0_float_x(ground + 3.0f));
                    }
                    vars->goal = vu0_add_xyz(vars->aim_point, offset);
                    if (vars->f50.area < 0 || area_contains_point(vars->goal, vars->f50.area)) {
                        found = 1;
                    }
                }
            }
        }
        near = 0;
        if (vars->spot_group < 0) {
            near = distance2(vars->goal, moby->position) < 1.0f;
        }
        moby_drift_move_to_point(moby, vars->goal, vars->aim_point, 0.23333335f);
        if ((moby_get_motion_vars(moby)->flags & 4) || (moby_get_motion_vars(moby)->flags & 0x200) || near) {
            moby_set_state(moby, 5, -1);
        }
        break;
    }
    case 5:
        if (vars->target) {
            vars->aim_point = track(moby, vars, 1.0f);
        }
        if (entered(moby) || moby_get_jump_state(moby)) {
            vars->timer = 45;
        }
        moby_drift_move_to_point(moby, vars->goal, vars->aim_point, 0.23333335f);
        if (timer_tick_short(&vars->timer)) {
            if (encounter_request_reinforcement(vars->encounter, moby, 0)) {
                moby_start_action(moby, 1, flying_enemy_fire_anim_callback, 0, 0, 0, 0.0f);
                moby_set_state(moby, 7, -1);
            } else {
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 6:
        moby_turn_toward_point(moby, vars->aim_point);
        flying_enemy_fire_barrels(moby);
        if (moby_get_jump_state(moby)) {
            func_L01_005B4F70(moby, 0);
            moby_set_state(moby, 7, -1);
        } else if (moby->state_timer > 90) {
            func_L01_005B4F70(moby, 0);
            moby_set_state(moby, 7, -1);
        }
        break;
    case 7:
        if (vars->target) {
            vars->aim_point = track(moby, vars, 1.0f);
            vars->goal = moby->position;
        }
        if (entered(moby)) {
            vars->timer = 15;
        }
        if (moby_get_action(moby) == 0) {
            moby_drift_move_to_point(moby, vars->goal, vars->aim_point, 0.23333335f);
        } else {
            moby_turn_toward_point(moby, vars->aim_point);
        }
        if (moby_get_jump_state(moby)) {
            vars->timer = 0;
            encounter_refund_reinforcement(moby);
        } else if (moby_get_action(moby) == 0 && timer_tick_short(&vars->timer)) {
            encounter_refund_reinforcement(moby);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 10: {
        FlyingEnemyMover *mover = &vars->f50;
        FlyingEnemyDebris *parts = &vars->f200;
        vu0_q turn[3];
        vu0_q *axes;

        if (entered(moby)) {
            f32 x, y, z;

            moby_start_action(moby, 2, 0, 0, 0, 0, 0.0f);
            moby->mode_flags |= 0x100;
            mover->speed = 0.0f;
            mover->turn_speed = 0.104719765f;
            x = rand_range(-1.0f, 1.0f);
            y = sqrt_asm(1.0f - x * x);
            if (rand_below(2)) {
                y = -y;
            }
            z = rand_range(-0.5f, 0.5f);
            vars->goal = vu0_set_xyz(vars->goal, row_of(x, y, z));
            vu0_normalize(&vars->goal);
            vars->saved_update_distance = moby->update_distance;
            moby->update_distance = 0xFF;
            vars->sound_handle = sound_play_moby(0, 4, moby);
            moby_motion_update(moby);
        }
        mover->speed = smaller(mover->speed + 0.016666668f, 0.6666667f);
        mover->turn_speed = larger(mover->turn_speed - 0.00029088822f, 0.0f);
        matrix_make_rotation_z(turn, 0.026179941f);
        vars->goal = vu0_turn_xyz(vars->goal, turn);
        spin_matrix(turn, vu0_turn_xyz(vars->goal, moby->basis), -mover->turn_speed);
        axes = moby->basis;
        turn_rows(axes, turn);
        mover->velocity = vu0_scale_xyz(axes[2], vu0_load_x(mover->speed));
        if (moby_motion_collide(moby, mover, 0) || moby->state_timer > 200.0f) {
            vu0_q center;
            vu0_q push;
            f32 radius;

            center = vu0_set_x(center, vu0_float_x(moby->f0[0] * 0.0009765625f));
            center = vu0_set_y(center, vu0_float_x(moby->f0[1] * 0.0009765625f));
            center = vu0_set_z(center, vu0_float_x(moby->f0[2] * 0.0009765625f));
            radius = moby->f0[3] * 0.0009765625f;
            if (mover->attached_moby) {
                Moby *other = mover->attached_moby;

                center = vu0_add_x(center, vu0_float_x(other->f0[0] * 0.0009765625f));
                center = vu0_add_y(center, vu0_float_x(other->f0[1] * 0.0009765625f));
                center = vu0_add_z(center, vu0_float_x(other->f0[2] * 0.0009765625f));
                center = vu0_scale_xyz(center, vu0_const_x(0x3F000000));
                radius = larger(radius, other->f0[3] * 0.0009765625f);
            }
            explosion_spawn(center, 0, 15, 10, 15, 20, 5, 2, radius * 0.3f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                          0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_00222B50);
            push = vector_limit_length(mover->velocity, 0.06666667f);
            moby_break_into_pieces(moby, parts->body_debris, push, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
            if (mover->attached_moby) {
                moby_break_into_pieces(mover->attached_moby, parts->attached_debris, push, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
            }
            if (vars->sound_handle != -1) {
                sound_stop_handle(vars->sound_handle);
                vars->sound_handle = -1;
            }
            sound_play_moby(7, 0, moby);
            moby->update_distance = vars->saved_update_distance;
            flying_enemy_retire(moby, 0);
        } else {
            moby->position = vu0_add_xyz(moby->position, mover->velocity);
            moby_spawn_tumble_smoke(moby);
        }
        break;
    }
    }
}
