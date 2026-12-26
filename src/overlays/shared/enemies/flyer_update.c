/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x10];
    s32 draw;
} MobyClass;

typedef struct {
    u8 pad00[4];
    s32 flags;
    u8 pad08[0x5C - 8];
    Moby *shadow;
    u8 pad60[0xD8 - 0x60];
    f32 fD8;
    f32 fDC;
} MotionVars;

typedef struct {
    u8 pad000[0x60];
    Moby *target;
    u8 pad064[0x110 - 0x64];
    s16 f110;
    u8 pad112[2];
    f32 gravity;
    u8 pad118[0x123 - 0x118];
    u8 action;
    u8 pad124[0x1D4 - 0x124];
    f32 floor;
    u8 pad1D8[0x210 - 0x1D8];
    vu0_q f210;
    u8 pad220[0x2E4 - 0x220];
    u16 f2E4;
    u8 pad2E6[0x34C - 0x2E6];
    s32 damage;
    u8 pad350[0x10];
    Moby *f360;
    u8 pad364[0x38E - 0x364];
    u8 f38E;
    u8 f38F;
    u8 pad390[0x470 - 0x390];
    s32 spline_index;
    u8 pad474[0x490 - 0x474];
    f32 roam;
    f32 turn;
    f32 speed;
    f32 near;
    s32 walk;
    s32 wait;
    s32 rest;
    s32 f4AC;
    u8 pad4B0[0x10];
    s32 f4C0;
    u8 pad4C4[4];
    f32 radius;
    f32 way;
    f32 above;
    u8 pad4D4[0xC];
    vu0_q home;
    vu0_q goal;
    vu0_q look;
    u8 pad510[8];
    f32 heading;
    u8 pad51C[4];
    vu0_q flight;
    vu0_q fall;
} FlyerVars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *class;
    u8 pad28[8];
    u8 f30;
    u8 pad31[0x36];
    u8 f67;
    u8 pad68[2];
    u16 state_frames;
    u8 pad6C[0x2C];
    s32 draw;
    u8 pad9C[0x10];
    FlyerVars *vars;
    u8 padB0[8];
    Moby *parent;
    s16 classId;
    u8 flags;
    u8 padBF;
    vu0_q fC0;
    u8 padD0[0x20];
    f32 rotation[4];
};

typedef struct {
    u8 pad00[0x20];
    u8 pad20[0x10];
} __attribute__((aligned(16))) Damage;

typedef struct {
    s32 f0;
    s32 (*call)(Moby *, s32, u8, s32, s32, s32);
} Hook;

extern s32 flyer_init(Moby *);
extern s32 flyer_reset(Moby *);
extern void flyer_die(Moby *);
extern s32 flyer_update_common(Moby *);
extern void flyer_keep_above_floor(Moby *);
extern s32 func_L01_003D6C58(Moby *, u8);
extern s32 flyer_post_update(Moby *);
extern s32 flyer_update_attack_entry(Moby *, s32);
extern s32 flyer_claim_attack_slot(Moby *);
extern s32 flyer_attack_action_callback(s32, s32);
extern u8 moby_get_jump_state(Moby *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_distance(f32, f32);
extern MotionVars *moby_get_motion_vars(Moby *);
extern s32 timer_tick(s32 *);
extern s32 moby_start_action(Moby *, s32, s32 (*)(s32, s32), s32, s32, s32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 func_L01_005B4EB0(Moby *, Moby *);
extern s32 moby_move_toward_point(Moby *, vu0_q, f32);
extern s32 moby_move_hold_heading(Moby *);
extern s32 moby_follow_spline_by_index(Moby *, s32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, void *);
extern s32 coll_sphere_push(vu0_q *, s32, Moby *, f32);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern vu0_q vector_spring_toward_position(vu0_q *, vu0_q *, vu0_q *, f32, f32, f32);
extern void spawn_effect_class_dispatch(void *, Moby *, vu0_q *, vu0_q *, s32, s32, s32);
extern void func_L01_0055B180(Moby *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32, u32, u32);
extern void damage_record_init_level(void *, Moby *, s32, f32);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, void *);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 mp_player_from_moby(Moby *);
extern s32 explosion_spawn(vu0_q, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);

extern s32 D_00222B20;
extern s32 D_00222B50[2];
extern vu0_q coll_normal;

/* 1 the first time it is asked in a state. */
static __inline__ s32 state_begins(Moby *moby) {
    if ((moby->flags ^ 1) & 1) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

/* The distance between two points, seen from above. */
static __inline__ f32 distance_xy(vu0_q b, vu0_q a) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q from, vu0_q to) {
    vu0_q saved[2];
    s32 acc;

    to = vu0_sub_xyz(from, to);
    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(to), vu0_ones(), acc), saved));
}

/* Moves the object on by its speed and keeps the place it came from. */
static __inline__ void move_on(Moby *moby, vu0_q *from, vu0_q *speed) {
    *from = moby->position;
    moby->position = vu0_add_xyz(moby->position, *speed);
}

/* Picks a goal round the place where the object started. */
static __inline__ void pick_goal(FlyerVars *vars) {
    vector_random_speed(&vars->goal, -vars->roam, vars->roam);
    vars->goal = vu0_add_xyz(vars->goal, vars->home);
}

/* The height of the ground below a point, or the floor of the object if that is higher. */
static __inline__ f32 height_at(Moby *moby, FlyerVars *vars, vu0_q spot) {
    f32 ground = collision_ground_height(spot, 0, moby, 0.5f, 32.0f);

    return ground > vars->floor ? ground : vars->floor;
}

/* Flies towards a point at a speed in units a second. */
static __inline__ void fly_to(Moby *moby, vu0_q spot, f32 speed) {
    moby_move_toward_point(moby, spot, speed * 0.016666668f);
}

/* Puts the goal one unit above the ground, or above the floor of the object if that is higher, and goes there. */
static __inline__ void go_to_goal(Moby *moby, FlyerVars *vars) {
    f32 height = height_at(moby, vars, vars->goal);

    vars->goal = vu0_set_z(vars->goal, vu0_float_x(height + 1.0f));
    fly_to(moby, vars->goal, vars->speed);
}

/* The offset of an angle and a length on the ground. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

/* Points a vector along an angle on the ground, w kept. */
static __inline__ void set_level(vu0_q *v, f32 angle, f32 length) {
    vu0_q level = at_angle(angle, length);

    *v = vu0_set_xyz(*v, level);
}

/* Whether a height is under a limit. */
static __inline__ s32 is_below(f32 height, f32 limit) {
    s32 below = height < limit;

    return (u8)below;
}

/* The angle from one point to another, seen from above. */
static __inline__ f32 angle_to(vu0_q to, vu0_q from) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Whether the goal is within the reach of the object, seen from above. */
static __inline__ s32 is_there(Moby *moby, FlyerVars *vars) {
    vu0_q saved[1], sum;

    sum = vu0_sum_xy(vu0_square(vu0_sub_xyz(moby->position, vars->goal)));
    saved[0] = sum;
    return vu0_read_x(sum) < vars->near * vars->near;
}

/* How far the look point is above or below the object. */
static __inline__ f32 height_to_look(Moby *moby, FlyerVars *vars) {
    return __builtin_fabsf(vu0_lane_z(vars->look) - vu0_lane_z(moby->position));
}

/* The last of the parent links from o, following at most eight of them. */
#define TOP(o) \
    ((o)->parent != NULL \
        ? ((o)->parent->parent != NULL \
        ? ((o)->parent->parent->parent != NULL \
        ? ((o)->parent->parent->parent->parent != NULL \
        ? ((o)->parent->parent->parent->parent->parent != NULL \
        ? ((o)->parent->parent->parent->parent->parent->parent != NULL \
        ? ((o)->parent->parent->parent->parent->parent->parent->parent != NULL \
        ? ((o)->parent->parent->parent->parent->parent->parent->parent->parent != NULL ? (o)->parent->parent->parent->parent->parent->parent->parent->parent : (o)->parent->parent->parent->parent->parent->parent->parent) \
        : (o)->parent->parent->parent->parent->parent->parent) \
        : (o)->parent->parent->parent->parent->parent) \
        : (o)->parent->parent->parent->parent) \
        : (o)->parent->parent->parent) \
        : (o)->parent->parent) \
        : (o)->parent) \
        : (o))

/* Update of a flying creature: roams round its home, circles and strikes its target, falls when it is hurt, and flies
 * off as a missile. offset is read before it is set, as on the disc: only its w is left. */
void flyer_update(Moby *moby) {
    FlyerVars *vars = moby->vars;
    s32 look;
    vu0_q from, spot, start, offset;

    if (flyer_init(moby)) {
        return;
    }
    look = 1;
    flyer_update_common(moby);
    switch (moby->state) {
    case 1:
    case 13:
        if (moby_get_jump_state(moby)) {
            break;
        }
        if (state_begins(moby)) {
            vars->rest = rand_int(15, 60);
            vars->wait = rand_int(240, 480);
            moby->f67 = 0;
            pick_goal(vars);
            if (vars->action == 3) {
                moby_start_action(moby, 5, 0, 0, 0, 0, 0.0f);
            }
        }
        if (moby->state == 1 && flyer_update_attack_entry(moby, 1)) {
            break;
        }
        if (moby->f67 == 0 && vars->action == 0) {
            go_to_goal(moby, vars);
            if (((moby_get_motion_vars(moby)->flags & 4) && moby_get_motion_vars(moby)->fDC == 0.0f && moby_get_motion_vars(moby)->fD8 == 0.0f)
                || timer_tick(&vars->wait)) {
                pick_goal(vars);
                vars->wait = rand_int(240, 480);
                moby->f67++;
            }
        } else {
            moby_move_hold_heading(moby);
            if (timer_tick(&vars->wait)) {
                vars->wait = rand_int(240, 480);
                moby->f67--;
            }
        }
        timer_tick(&vars->rest);
        break;
    case 2:
        if (moby_get_jump_state(moby)) {
            break;
        }
        if (state_begins(moby)) {
            vars->rest = rand_int(0, 30);
            vars->walk = rand_int(100, 400);
            if (vars->action == 3) {
                moby_start_action(moby, 5, 0, 0, 0, 0, 0.0f);
            }
        }
        if (vars->action == 0 && vars->walk == 0) {
            moby_set_state(moby, 1, -1);
        }
        moby_move_hold_heading(moby);
        timer_tick(&vars->rest);
        timer_tick(&vars->walk);
        flyer_update_attack_entry(moby, 1);
        break;
    case 3:
        if (moby_get_jump_state(moby)) {
            break;
        }
        look = 0;
        if (state_begins(moby)) {
            vars->walk = rand_int(100, 400);
            vars->radius = rand_range(8.0f, 13.0f);
        }
        if (!flyer_update_attack_entry(moby, 0)) {
            vars->walk = rand_int(100, 400);
        }
        if (timer_tick(&vars->f4C0)) {
            f32 angle = angle_to(moby->position, vars->look);

            angle = angle_add(angle, vars->turn * 0.017453292f);
            offset = vu0_set_xyz(offset, at_angle(angle, vars->radius));
            offset = vu0_add_xyz(offset, vars->look);
            offset = vu0_set_z(offset, vu0_float_x(height_at(moby, vars, vars->look) + vars->above));
            fly_to(moby, offset, vars->speed * 4.0f);
            if (vars->f110 > 20) {
                vars->f4C0 = 20;
            }
        } else {
            s32 close;

            collision_ground_height(vars->look, 0, moby, 0.5f, 32.0f);
            fly_to(moby, vars->look, vars->speed * 4.0f);
            close = 0;
            if (distance_xy(vars->look, moby->position) < 2.25f && height_to_look(moby, vars) < 1.0f) {
                close = 1;
            }
            if ((u8)close) {
                moby_set_state(moby, 4, -1);
            }
        }
        if (angle_distance(vars->heading, angle_to(moby->position, vars->look)) < 1.0471976f && flyer_claim_attack_slot(moby)) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_get_jump_state(moby)) {
            break;
        }
        look = 0;
        if (state_begins(moby)) {
            vars->walk = rand_int(100, 400);
        }
        if (vars->action == 0) {
            f32 speed;

            if (!flyer_update_attack_entry(moby, 0)) {
                vars->walk = rand_int(100, 400);
            }
            if (vars->target != 0) {
                func_L01_005B4EB0(moby, vars->target);
            }
            speed = vars->speed;
            if (vars->action != 3) {
                s32 far = 0;

                if (distance_xy(vars->look, moby->position) > 3.0f || height_to_look(moby, vars) > 1.0f) {
                    far = 1;
                }
                if ((u8)far) {
                    speed *= 5.0f;
                } else if (vars->action != 3) {
                    moby_start_action(moby, 2, flyer_attack_action_callback, 0, 0, 0, 0.0f);
                }
            }
            collision_ground_height(vars->look, 0, moby, 0.5f, 32.0f);
            fly_to(moby, vars->look, speed);
        } else {
            moby_move_hold_heading(moby);
        }
        break;
    case 5:
        if (moby_get_jump_state(moby)) {
            break;
        }
        look = 0;
        if (moby_follow_spline_by_index(moby, vars->spline_index, vars->speed * 0.016666668f)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 6:
        if (moby_get_jump_state(moby)) {
            break;
        }
        look = 0;
        go_to_goal(moby, vars);
        if ((u8)is_there(moby, vars)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 7: {
        s32 drawn;

        moby->rotation[0] = angle_add(moby->rotation[0], 0.06981318f);
        moby->rotation[1] = angle_add(moby->rotation[1], 0.18907733f);
        move_on(moby, &from, &vars->fall);
        vars->fall = vu0_sub_z(vars->fall, vu0_float_x(vars->gravity * 0.00027777778f));
        drawn = moby->parent->draw != 0;
        if (drawn) {
            moby->parent->draw = 0;
            if (moby_get_motion_vars(moby->parent)->shadow != 0) {
                moby_get_motion_vars(moby->parent)->shadow->draw = 0;
            }
        }
        if (coll_test_line(&from, &moby->position, 0, moby, 0) || coll_sphere_push(&moby->position, 0, moby, 0.7f)) {
            vars->fall = vector_reflect_off_plane(vars->fall, coll_normal);
            vars->fall = vu0_scale_xyz(vars->fall, vu0_const_x(0x3F19999A));
        }
        {
            f32 z = vec_z(moby->position);

            if (is_below(z, collision_ground_height(moby->position, 0, moby, 0.5f, 32.0f) + 0.9f)) {
                moby_set_state(moby, 8, -1);
            }
        }
        if (drawn) {
            moby->parent->draw = moby->parent->class->draw;
            if (moby_get_motion_vars(moby->parent)->shadow != 0) {
                moby_get_motion_vars(moby->parent)->shadow->draw = 0;
            }
        }
        break;
    }
    case 8: {
        f32 height;

        spot = moby->position;
        height = collision_ground_height(spot, 0, moby, 0.5f, 32.0f);
        spot = vu0_set_z(spot, vu0_float_x(height));
        spot = vu0_add_z(spot, vu0_const_x(0x3F800000));
        vector_spring_toward_position(&moby->position, &spot, &vars->fall, 0.033333335f, 0.033333335f, 4.0f);
        if (distance(moby->position, spot) < 0.05f) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    case 9:
        if (state_begins(moby)) {
            vars->wait = rand_int(0, 90);
        }
        look = 0;
        if (timer_tick(&vars->wait)) {
            flyer_reset(moby);
            spawn_effect_class_dispatch(&D_00222B20, moby, &moby->position, (vu0_q *)moby->rotation, 0, 0, 0);
            vars->f4AC = 60;
            vars->f38F = 1;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 10:
        if (state_begins(moby)) {
            vars->wait = rand_int(30, 60);
        }
        moby_move_hold_heading(moby);
        if (timer_tick(&vars->wait)) {
            func_L01_0055B180(moby, &moby->position, (vu0_q *)moby->rotation, 1, 2, 3, 45, 45, 0xFF8040, 0x8F1010);
        }
        break;
    case 11:
        if (state_begins(moby)) {
            if (vars->f360 != 0) {
                set_level(&vars->flight, angle_to(vars->f360->position, moby->position), -1.0f);
            } else {
                vars->flight = vu0_scale_xyz(moby->fC0, vu0_const_x(0xBF800000));
            }
            vars->way = 0.0f;
            vars->flight = vu0_set_w(vars->flight, vu0_w_bits(0x45AFDF66));
            moby->f30 = 0xFF;
        }
        move_on(moby, &start, &vars->flight);
        vars->way += length_of(vars->flight);
        {
            Damage damage;

            damage_record_init_level(&damage, moby, 0x800, vars->damage);
            if (coll_test_line(&start, &moby->position, 0, moby, &damage) || coll_test_sphere(&moby->position, 1.0f, 0, moby, &damage)
                || vars->way >= 40.0f || moby->state_frames > 120) {
                if (vars->f360 != 0 && TOP(vars->f360) != NULL && TOP(vars->f360)->classId == 0x23F7) {
                    Hook *hook = class_vtable_get(0x2682, 0, 0x28);

                    if (hook != 0 && hook->call != 0) {
                        hook->call(moby, mp_player_from_moby(TOP(vars->f360)), vars->f38E, 0, 0, 0);
                    }
                }
                explosion_spawn(moby->position, 0.6f, 0, 15, 15, 15, 15, 30, 3, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_00222B50);
                sound_play_moby(0, 0, moby);
                moby_break_into_pieces(moby, vars->f2E4, vars->f210, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
                moby_set_state(moby, 12, -1);
            }
        }
        break;
    case 12:
        flyer_die(moby);
        moby->f30 = 0x40;
        return;
    case 14:
    case 15:
        break;
    }
    flyer_post_update(moby);
    func_L01_003D6C58(moby, look);
    flyer_keep_above_floor(moby);
}
