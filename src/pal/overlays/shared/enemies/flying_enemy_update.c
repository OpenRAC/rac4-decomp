/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

/* How the object moves: along a path, and its speed and spin when it falls. */
typedef struct {
    u8 pad000[0x48];
    s32 area;
    u8 pad04C[0x10];
    Moby *part;
    u8 pad060[0xBC - 0x60];
    f32 speed;
    u8 pad0C0[0xDC - 0xC0];
    f32 spin;
    u8 pad0E0[0x10A - 0xE0];
    u8 point;
    u8 last;
    u8 *path;
    u8 pad110[0x120 - 0x110];
    vu0_q velocity;
} Motion;

/* The pieces the object breaks into. */
typedef struct {
    u8 pad00[0x44];
    u16 pieces;
    s16 partPieces;
} Debris;

typedef struct {
    u8 pad000[0x50];
    Motion motion;
    u8 pad180[0x200 - 0x50 - sizeof(Motion)];
    Debris debris;
    u8 pad248[0x310 - 0x200 - sizeof(Debris)];
    vu0_q target;
    Moby *enemy;
    u8 pad324[0x3C0 - 0x324];
    void *f3C0;
    u8 pad3C4[0x418 - 0x3C4];
    s32 intro_path;
    s32 f41C;
    u8 pad420[0x5D0 - 0x420];
    vu0_q f5D0;
    vu0_q offset;
    vu0_q goal;
    vu0_q home;
    u8 pad610[0xC];
    s32 sound;
    s16 timer;
    u8 pad622[0x632 - 0x622];
    u8 f632;
    u8 alpha;
} Vars;

struct Moby {
    f32 sphere[4];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 alpha;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x34];
    u16 charge;
    u8 pad6C[0x40];
    Vars *vars;
    u8 padB0[0xE];
    u8 entered;
    u8 padBF;
    vu0_q basis[3];
};

typedef struct {
    u8 pad00[4];
    s32 flags;
} FlyingEnemyMotionVars;

extern s32 D_00223220;
extern u8 *level_splines[];
extern s32 D_L00_00222390[2];

extern void explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 timer_tick_short(s16 *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern FlyingEnemyMotionVars *moby_get_motion_vars_pal(void *);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32,
                          s32, s32);
extern s32 area_contains_point(vu0_q, s32);
extern s32 moby_start_action_pal(Moby *, s32, void *, s32, s32, s32, f32);
extern s32 moby_get_action_pal(void *);
extern s32 moby_get_jump_state_pal(void *);
extern s32 moby_motion_collide(Moby *, Motion *, s32);
extern void moby_motion_update(Moby *);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void matrix_make_rotation_z(vu0_q *, f32);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern void moby_drift_move_to_point(Moby *, vu0_q, vu0_q, f32);
extern void moby_drift_hover_in_place(Moby *);
extern s32 moby_drift_follow_path(Moby *, s32, f32);
extern void flying_enemy_retire(Moby *, s32);
extern void flying_enemy_fire_barrels(Moby *);
extern s32 flying_enemy_fire_anim_callback(void *, s32);
extern void moby_spawn_tumble_smoke(Moby *);
extern s32 encounter_request_reinforcement(void *, Moby *, s32);
extern s32 encounter_refund_reinforcement(Moby *);
extern vu0_q moby_group_find_second_best_spot(Moby *, s32);
extern s32 moby_turn_toward_point(Moby *, vu0_q);
extern void func_L01_005B9478(Moby *, s32);
extern u8 path_find_nearest_point(vu0_q, void *, s32);
extern f32 difficulty_scale_value(f32);
extern vu0_q projectile_lead_target(Moby *, void *, vu0_q, f32, f32);

/* Whether this is the first run of the current state. */
static inline s32 enterState(Moby *moby) {
    s32 first = (moby->entered ^ 1) & 1;

    if (first != 0) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

static inline f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

static inline f32 lengthSquaredXY(vu0_q v) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(sum[0]);
}

static inline s32 isBelow(vu0_q v, f32 height) {
    return vec_z(v) - 3.0f < height;
}

static inline vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

static inline f32 smaller(f32 a, f32 b) {
    return b < a ? b : a;
}

static inline f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

/* A row of three numbers. */
static inline vu0_q row_of(f32 x, f32 y, f32 z) {
    vu0_q xy = vu0_quad_floats(x, y);

    return vu0_join(xy, vu0_z_and_zero(z));
}

/* The matrix of a turn round an axis. */
static inline void spin_matrix(vu0_q *m, vu0_q axis, f32 angle) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes;
    f32 x, y, z, s, c;
    f32 xx, yy, zz;

    x = vec_x(axis);
    y = vec_y(axis);
    z = vec_z(axis);
    xx = x * x;
    yy = y * y;
    zz = z * z;
    lanes = vu0_call_c60(angle, vf15);
    pair[0] = s = vec_x(lanes);
    pair[1] = c = vec_x(__builtin_prot3w(lanes));
    m[0] = row_of(xx + (1.0f - xx) * c, x * y * (1.0f - c) + z * s, x * z * (1.0f - c) - y * s);
    m[1] = row_of(x * y * (1.0f - c) - z * s, yy + (1.0f - yy) * c, y * z * (1.0f - c) + x * s);
    m[2] = row_of(x * z * (1.0f - c) + y * s, y * z * (1.0f - c) - x * s, zz + (1.0f - zz) * c);
}

static inline void turn(vu0_q *v, const vu0_q *m) {
    *v = vu0_turn_xyz(*v, m);
}

/* Turns the three rows of a matrix by another one. */
static inline void turn_rows(vu0_q *m, const vu0_q *by) {
    vu0_q a = m[0], b = m[1], c = m[2];
    vu0_q x = by[0], y = by[1], z = by[2];
    s32 acc;

    m[0] = vu0_turn_row(a, x, y, z, acc);
    m[1] = vu0_turn_row(b, x, y, z, acc);
    m[2] = vu0_turn_row(c, x, y, z, acc);
}

/* Aims at where the enemy will be. */
static inline void aim(Moby *moby, Vars *vars) {
    f32 time = difficulty_scale_value(1.2f);

    vars->target = projectile_lead_target(moby, vars->enemy, pack(vu0_xy_const(0, 0), vu0_z_const(0)), time, 0.0f);
}

/* Runs the state of the moby. In case 10 the w lane of centre is never set, as on the disc. */
void flying_enemy_update(Moby *moby) {
    Vars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        break;
    case 1:
        if (enterState(moby)) {
            vars->timer = rand_int_pal(0xD0, 0x21E);
            func_L01_005B9478(moby, 0);
        }
        vars->goal = moby->position;
        moby_drift_hover_in_place(moby);
        if (moby_get_action_pal(moby) == 0 && timer_tick_short(&vars->timer) != 0) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (enterState(moby)) {
            f32 range = rand_range_pal(0.0f, 6.0f);
            vu0_q offset = vector_level_from_angle(&D_00223220, range, rand_range_pal(-3.1415927f, 3.1415927f));

            vars->goal = vu0_add_xyz(vars->home, offset);
        }
        moby_drift_move_to_point(moby, vars->goal, vars->goal, 0.120000005f);
        if ((moby_get_motion_vars_pal(moby)->flags & 4) || (moby_get_motion_vars_pal(moby)->flags & 0x200)
            || (moby_get_motion_vars_pal(moby)->flags & 0x400)) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 3:
        if (enterState(moby)) {
            if (vars->intro_path >= 0) {
                Motion *motion = &vars->motion;
                u8 *path = level_splines[vars->intro_path];

                motion->path = path;
                motion->point = path_find_nearest_point(moby->position, path, 1);
                motion->last = path[0] - 1;
            }
        }
        if (moby_drift_follow_path(moby, vars->intro_path, 0.28000003f) != 0 || (moby_get_motion_vars_pal(moby)->flags & 0x200)
            || (moby_get_motion_vars_pal(moby)->flags & 0x400)) {
            vars->home = moby->position;
            vars->f632 = 1;
            func_00474368(moby, 5, 2);
        }
        break;
    case 4: {
        s32 there;

        if (enterState(moby)) {
            if (vars->f41C >= 0) {
                vars->goal = moby_group_find_second_best_spot(moby, vars->f41C);
            } else {
                s32 found = 0;
                s32 i;

                if (vars->motion.area >= 0) {
                    vu0_q from = vu0_sub_xyz(moby->position, vu0_scale_xyz(vars->offset, vu0_float_x(vec_w(vars->offset))));

                    if (area_contains_point(from, vars->motion.area) == 0) {
                        vu0_q way = vu0_sub_xyz(vars->f5D0, from);
                        f32 distance = length(way);

                        if (distance < 15.0f) {
                            vars->goal = vars->f5D0;
                        } else {
                            vars->goal = vu0_add_xyz(vu0_resize_at_slot(&way, 1.0f / distance), from);
                        }
                        found = 1;
                    }
                }
                for (i = 0; !found && i < 5; i++) {
                    f32 range = lerp_float_pal(15.0f, 20.0f, rand_range_pal(0.0f, 1.0f));
                    f32 angle = math_atan2_pal(vec_x(moby->position) - vec_x(vars->target), vec_y(moby->position) - vec_y(vars->target));
                    vu0_q offset = vector_level_from_angle(&D_00223220, range, angle_add_pal(angle, rand_range_pal(-0.5235988f, 0.5235988f)));
                    f32 height = collision_ground_height(offset, 0, 0, 0.5f, 32.0f);
                    u8 below = isBelow(offset, height);

                    if (below) {
                        offset = vu0_set_z(offset, vu0_float_x(height + 3.0f));
                    }
                    vars->goal = vu0_add_xyz(vars->target, offset);
                    if (vars->motion.area < 0 || area_contains_point(vars->goal, vars->motion.area) != 0) {
                        found = 1;
                    }
                }
            }
        }
        there = 0;
        if (vars->f41C < 0) {
            there = lengthSquaredXY(vu0_sub_xyz(vars->goal, moby->position)) < 1.0f ? 1 : 0;
        }
        moby_drift_move_to_point(moby, vars->goal, vars->target, 0.28000003f);
        if ((moby_get_motion_vars_pal(moby)->flags & 4) || (moby_get_motion_vars_pal(moby)->flags & 0x200) || there) {
            func_00474368(moby, 5, -1);
        }
        break;
    }
    case 5:
        if (vars->enemy != 0) {
            aim(moby, vars);
        }
        if (enterState(moby) || moby_get_jump_state_pal(moby) != 0) {
            vars->timer = 0x25;
        }
        moby_drift_move_to_point(moby, vars->goal, vars->target, 0.28000003f);
        if (timer_tick_short(&vars->timer) != 0) {
            if (encounter_request_reinforcement(vars->f3C0, moby, 0) != 0) {
                moby_start_action_pal(moby, 1, flying_enemy_fire_anim_callback, 0, 0, 0, 0.0f);
                func_00474368(moby, 7, -1);
            } else {
                func_00474368(moby, 4, -1);
            }
        }
        break;
    case 6:
        moby_turn_toward_point(moby, vars->target);
        flying_enemy_fire_barrels(moby);
        if (moby_get_jump_state_pal(moby) != 0) {
            func_L01_005B9478(moby, 0);
            func_00474368(moby, 7, -1);
        } else if (moby->charge > 0x4B) {
            func_L01_005B9478(moby, 0);
            func_00474368(moby, 7, -1);
        }
        break;
    case 7:
        if (vars->enemy != 0) {
            aim(moby, vars);
            vars->goal = moby->position;
        }
        if (enterState(moby)) {
            vars->timer = 0xC;
        }
        if (moby_get_action_pal(moby) == 0) {
            moby_drift_move_to_point(moby, vars->goal, vars->target, 0.28000003f);
        } else {
            moby_turn_toward_point(moby, vars->target);
        }
        if (moby_get_jump_state_pal(moby) != 0) {
            vars->timer = 0;
            encounter_refund_reinforcement(moby);
        } else if (moby_get_action_pal(moby) == 0 && timer_tick_short(&vars->timer) != 0) {
            encounter_refund_reinforcement(moby);
            func_00474368(moby, 4, -1);
        }
        break;
    case 8:
    case 9:
        break;
    case 10: {
        Motion *motion = &vars->motion;
        Debris *debris = &vars->debris;
        vu0_q *basis;
        vu0_q rows[3];
        vu0_q centre;

        if (enterState(moby)) {
            f32 x, y;

            moby_start_action_pal(moby, 2, 0, 0, 0, 0, 0.0f);
            moby->flags |= 0x100;
            motion->speed = 0.0f;
            motion->spin = 0.12566371f;
            x = rand_range_pal(-1.0f, 1.0f);
            y = sqrt_asm(1.0f - x * x);
            if (rand_below_pal(2) != 0) {
                y = -y;
            }
            {
                vu0_q away = row_of(x, y, rand_range_pal(-0.5f, 0.5f));

                vars->goal = vu0_set_xyz(vars->goal, away);
            }
            vu0_normalize(&vars->goal);
            vars->alpha = moby->alpha;
            moby->alpha = 0xFF;
            vars->sound = sound_play_moby_pal(0, 4, moby);
            moby_motion_update(moby);
        }
        motion->speed = smaller(motion->speed + 0.024f, 0.8000001f);
        motion->spin = larger(motion->spin - 0.00041887906f, 0.0f);
        matrix_make_rotation_z(rows, 0.03141593f);
        turn(&vars->goal, rows);
        spin_matrix(rows, vu0_turn_xyz(vars->goal, moby->basis), -motion->spin);
        basis = moby->basis;
        turn_rows(basis, rows);
        motion->velocity = vu0_scale_xyz(basis[2], vu0_load_x(motion->speed));
        if (moby_motion_collide(moby, motion, 0) != 0 || moby->charge > 167.0f) {
            f32 radius = moby->sphere[3] * 0.0009765625f;
            vu0_q push;

            centre = vu0_set_x(centre, vu0_float_x(moby->sphere[0] * 0.0009765625f));
            centre = vu0_set_y(centre, vu0_float_x(moby->sphere[1] * 0.0009765625f));
            centre = vu0_set_z(centre, vu0_float_x(moby->sphere[2] * 0.0009765625f));
            if (motion->part != 0) {
                centre = vu0_add_x(centre, vu0_float_x(motion->part->sphere[0] * 0.0009765625f));
                centre = vu0_add_y(centre, vu0_float_x(motion->part->sphere[1] * 0.0009765625f));
                centre = vu0_add_z(centre, vu0_float_x(motion->part->sphere[2] * 0.0009765625f));
                centre = vu0_scale_xyz(centre, vu0_const_x(0x3F000000));
                radius = larger(radius, motion->part->sphere[3] * 0.0009765625f);
            }
            explosion_spawn(centre, 0, 15, 10, 15, 20, 5, 2, radius * 0.3f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0,
                          0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0,
                          0, *(vu0_q *)D_L00_00222390);
            push = vector_limit_length(motion->velocity, 0.080000006f);
            moby_break_into_pieces(moby, debris->pieces, push, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f,
                          0, 3, 0, 0);
            if (motion->part != 0) {
                moby_break_into_pieces(motion->part, debris->partPieces, push, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23,
                              1.0f, 1.0f, 0, 3, 0, 0);
            }
            if (vars->sound != -1) {
                sound_stop_handle(vars->sound);
                vars->sound = -1;
            }
            sound_play_moby_pal(7, 0, moby);
            moby->alpha = vars->alpha;
            flying_enemy_retire(moby, 0);
        } else {
            moby->position = vu0_add_xyz(moby->position, motion->velocity);
            moby_spawn_tumble_smoke(moby);
        }
        break;
    }
    }
}
