/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

/* What the creature keeps for itself. */
typedef struct {
    u8 pad000[0x60];
    s32 target;
    u8 pad064[0x110 - 0x64];
    s16 f110;
    f32 f114;
    u8 pad118[0x123 - 0x118];
    u8 f123;
    u8 pad124[0x1D4 - 0x124];
    f32 floor;
    u8 pad1D8[0x210 - 0x1D8];
    vu0_q f210;
    u8 pad220[0x2E4 - 0x220];
    u16 f2E4;
    u8 pad2E6[0x34C - 0x2E6];
    s32 f34C;
    u8 pad350[0x360 - 0x350];
    Moby *f360;
    u8 pad364[0x38E - 0x364];
    u8 f38E;
    u8 f38F;
    u8 pad390[0x470 - 0x390];
    s32 spline_index;
    u8 pad474[0x490 - 0x474];
    f32 range;
    f32 turn; /* degrees */
    f32 rate; /* a second */
    f32 reach;
    s32 f4A0;
    s32 f4A4;
    s32 f4A8;
    s32 f4AC;
    u8 pad4B0[0x4C0 - 0x4B0];
    s32 f4C0;
    u8 pad4C4[4];
    f32 f4C8;
    f32 way; /* how far it has flown */
    f32 f4D0;
    u8 pad4D4[0x4E0 - 0x4D4];
    vu0_q home;
    vu0_q goal;
    vu0_q aim;
    u8 pad510[8];
    f32 f518;
    u8 pad51C[4];
    vu0_q dir;
    vu0_q vel;
} FlyerVars;

typedef struct {
    u8 pad00[0x10];
    s32 collision;
} Class;

/* An object. */
struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *cls;
    u8 pad28[8];
    u8 f30;
    u8 pad31[0x67 - 0x31];
    u8 f67;
    u8 pad68[2];
    u16 state_frames;
    u8 pad6C[0x98 - 0x6C];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    FlyerVars *vars;
    u8 padB0[8];
    Moby *parent;
    s16 cls_id;
    u8 entered;
    u8 padBF;
    vu0_q fC0;
    u8 padD0[0xF0 - 0xD0];
    vu0_q rotation;
};

typedef struct {
    u8 pad00[0x98];
    s32 f98;
} Part;

/* The motion that plays. */
typedef struct {
    s32 f0;
    s32 flags;
    u8 pad08[0x5C - 8];
    Part *part;
    u8 pad60[0xD8 - 0x60];
    f32 fD8;
    f32 fDC;
} MotionVars;

typedef struct {
    u8 pad00[4];
    void (*f4)(Moby *, s32, s32, s32, s32, s32);
} Handler;

typedef struct {
    vu0_q f0[2];
} Damage;

extern u8 D_221280;
extern vu0_q coll_normal;
extern s32 D_L00_00222390[2];

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, void *);
extern s32 coll_sphere_push(vu0_q *, f32, s32, Moby *);
extern s32 timer_tick_pal(s32 *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern Handler *class_vtable_get_pal(s32, s32, s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern MotionVars *moby_get_motion_vars_pal(Moby *);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 moby_start_action_pal(Moby *, s32, void *, s32, s32, s32, f32);
extern s32 moby_get_jump_state_pal(Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern s32 mp_player_from_moby(Moby *);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, void *, f32);
extern void vector_spring_toward_position(vu0_q *, vu0_q *, vu0_q *, f32, f32, f32);
extern s32 flyer_init(Moby *);
extern void flyer_reset(Moby *);
extern void flyer_die(Moby *);
extern s32 flyer_update_common(Moby *);
extern s32 flyer_keep_above_floor(Moby *);
extern void func_L01_003D7100(Moby *, s32);
extern s32 flyer_post_update(Moby *);
extern s32 flyer_update_attack_entry(Moby *, s32);
extern s32 flyer_claim_attack_slot(Moby *);
extern void flyer_attack_action_callback(void);
extern s32 spawn_effect_class_dispatch(void *, Moby *, vu0_q *, vu0_q *, s32, s32, s32);
extern void func_L01_0055DD70(Moby *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32, u32, u32);
extern void damage_record_init_level(void *, Moby *, s32, f32);
extern s32 moby_move_toward_point(Moby *, vu0_q, f32);
extern void moby_move_hold_heading(Moby *);
extern s32 moby_follow_spline_by_index(Moby *, s32, f32);
extern s32 func_L01_005B93B8(Moby *, s32);

/* The last of the parent links from o, following at most eight of them. */
#define ROOT(o) \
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

/* Whether this is the first update since the last change of state. */
static __inline__ s32 is_first(Moby *moby) {
    u8 entered = moby->entered;

    if ((entered ^ 1) & 1) {
        moby->entered = entered | 1;
        return 1;
    }
    return 0;
}

/* A time of 60 updates a second in the 50 of this version. */
static __inline__ s32 frames(s32 time) {
    return (time * 5 + 2) / 6;
}

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* Moves the point p by d. */
static __inline__ void add_to(vu0_q *p, vu0_q *d) {
    *p = vu0_add_xyz(*p, *d);
}

/* The distance of two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(b, a);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(d, d), vu0_ones()), saved));
}

/* The distance of two points on the ground. */
static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The square of the distance of two points on the ground. */
static __inline__ f32 flat_square(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b)));
    return vu0_read_x(sum[0]);
}

/* The direction from b to a on the ground. */
static __inline__ f32 heading(vu0_q a, vu0_q b) {
    return math_atan2_pal(vec_x(a) - vec_x(b), vec_y(a) - vec_y(b));
}

/* The sine and the cosine of an angle, also kept in a slot. */
#define SIN_COS(angle, s, c) \
    { \
        f32 sc[2]; \
        s32 vf15; \
        vu0_q y, lanes = vu0_call_c60(angle, vf15); \
        s = vec_x(lanes); \
        sc[0] = s; \
        __asm__("prot3w %0, %1" : "=r"(y) : "r"(lanes)); \
        c = vec_x(y); \
        sc[1] = c; \
    }

/* Picks a point round the home of the creature. */
static __inline__ void pick_goal(FlyerVars *vars) {
    vector_random_speed_pal(&vars->goal, -vars->range, vars->range);
    vars->goal = vu0_add_xyz(vars->goal, vars->home);
}

/* The height of the ground below p, but not below the floor. */
static __inline__ f32 height(Moby *moby, FlyerVars *vars, vu0_q p) {
    f32 ground = collision_ground_height(p, 0, moby, 0.5f, 32.0f);
    f32 floor = vars->floor;

    return floor < ground ? ground : floor;
}

/* Flies to p with four times the usual speed. */
static __inline__ void hurry_to(Moby *moby, FlyerVars *vars, vu0_q p) {
    f32 rate = vars->rate;

    rate *= 4.0f;
    moby_move_toward_point(moby, p, rate * 0.020000001f);
}

/* Flies to the goal, a little above the ground. */
static __inline__ void fly_to_goal(Moby *moby, FlyerVars *vars) {
    f32 z = height(moby, vars, vars->goal) + 1.0f;

    vars->goal = vu0_set_z(vars->goal, vu0_float_x(z));
    moby_move_toward_point(moby, vars->goal, vars->rate * 0.020000001f);
}

/* Whether the creature is at its goal. */
static __inline__ s32 at_goal(Moby *moby, FlyerVars *vars) {
    return flat_square(moby->position, vars->goal) < vars->reach * vars->reach;
}

static __inline__ s32 is_near(Moby *moby, FlyerVars *vars) {
    s32 near = 0;

    if (flat_distance(moby->position, vars->aim) < 2.25f && fabs_asm(vu0_lane_z(vars->aim) - vu0_lane_z(moby->position)) < 1.0f) {
        near = 1;
    }
    return near;
}

static __inline__ s32 is_far(Moby *moby, FlyerVars *vars) {
    s32 far = 0;

    if (flat_distance(moby->position, vars->aim) > 3.0f || fabs_asm(vu0_lane_z(vars->aim) - vu0_lane_z(moby->position)) > 1.0f) {
        far = 1;
    }
    return far;
}

/* Whether the creature is on the ground. */
static __inline__ s32 is_down(Moby *moby) {
    return vec_z(moby->position) < collision_ground_height(moby->position, 0, moby, 0.5f, 32.0f) + 0.89999998f;
}

/* Runs the state of a flying enemy: it wanders round its home, waits, circles its target, dives at it and goes back. */
void flyer_update(Moby *moby) {
    FlyerVars *vars = moby->vars;
    s32 shown;

    if (flyer_init(moby)) {
        return;
    }
    flyer_update_common(moby);
    shown = 1;
    switch (moby->state) {
    case 1:
    case 13:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        if (is_first(moby)) {
            vars->f4A8 = frames(rand_int_pal(15, 60));
            vars->f4A4 = frames(rand_int_pal(200, 400));
            moby->f67 = 0;
            pick_goal(vars);
            if (vars->f123 == 3) {
                moby_start_action_pal(moby, 5, NULL, 0, 0, 0, 0.0f);
            }
        }
        if (moby->state == 1 && flyer_update_attack_entry(moby, 1)) {
            break;
        }
        if (moby->f67 == 0 && vars->f123 == 0) {
            fly_to_goal(moby, vars);
            if (((moby_get_motion_vars_pal(moby)->flags & 4) && moby_get_motion_vars_pal(moby)->fDC == 0.0f && moby_get_motion_vars_pal(moby)->fD8 == 0.0f) ||
                timer_tick_pal(&vars->f4A4)) {
                pick_goal(vars);
                vars->f4A4 = frames(rand_int_pal(200, 400));
                moby->f67++;
            }
        } else {
            moby_move_hold_heading(moby);
            if (timer_tick_pal(&vars->f4A4)) {
                vars->f4A4 = frames(rand_int_pal(200, 400));
                moby->f67--;
            }
        }
        timer_tick_pal(&vars->f4A8);
        break;
    case 2:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        if (is_first(moby)) {
            vars->f4A8 = frames(rand_int_pal(0, 30));
            vars->f4A0 = frames(rand_int_pal(100, 400));
            if (vars->f123 == 3) {
                moby_start_action_pal(moby, 5, NULL, 0, 0, 0, 0.0f);
            }
        }
        if (vars->f123 == 0 && vars->f4A0 == 0) {
            func_00474368(moby, 1, -1);
        }
        moby_move_hold_heading(moby);
        timer_tick_pal(&vars->f4A8);
        timer_tick_pal(&vars->f4A0);
        flyer_update_attack_entry(moby, 1);
        break;
    case 3:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        shown = 0;
        if (is_first(moby)) {
            vars->f4A0 = frames(rand_int_pal(100, 400));
            vars->f4C8 = rand_range_pal(8.0f, 13.0f);
        }
        if (!flyer_update_attack_entry(moby, 0)) {
            vars->f4A0 = frames(rand_int_pal(100, 400));
        }
        if (timer_tick_pal(&vars->f4C0)) {
            vu0_q place;
            f32 angle, s, c, x, y, radius;

            angle = angle_add_pal(heading(moby->position, vars->aim), vars->turn * 0.017453292f);
            radius = vars->f4C8;
            SIN_COS(angle, s, c)
            y = s * radius;
            x = c * radius;
            place = vu0_set_xyz(place, vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0)));
            place = vu0_add_xyz(place, vars->aim);
            hurry_to(moby, vars, vu0_set_z(place, vu0_float_x(height(moby, vars, vars->aim) + vars->f4D0)));
            if (vars->f110 >= 18) {
                vars->f4C0 = 17;
            }
        } else {
            collision_ground_height(vars->aim, 0, moby, 0.5f, 32.0f);
            hurry_to(moby, vars, vars->aim);
            if ((u8)is_near(moby, vars)) {
                func_00474368(moby, 4, -1);
            }
        }
        if (angle_distance(vars->f518, heading(moby->position, vars->aim)) < 1.0471976f && flyer_claim_attack_slot(moby)) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        shown = 0;
        if (is_first(moby)) {
            vars->f4A0 = frames(rand_int_pal(100, 400));
        }
        if (vars->f123 == 0) {
            f32 rate;

            if (!flyer_update_attack_entry(moby, 0)) {
                vars->f4A0 = frames(rand_int_pal(100, 400));
            }
            if (vars->target != 0) {
                func_L01_005B93B8(moby, vars->target);
            }
            rate = vars->rate;
            if (vars->f123 != 3) {
                if ((u8)is_far(moby, vars)) {
                    rate *= 5.0f;
                } else if (vars->f123 != 3) {
                    moby_start_action_pal(moby, 2, flyer_attack_action_callback, 0, 0, 0, 0.0f);
                }
            }
            collision_ground_height(vars->aim, 0, moby, 0.5f, 32.0f);
            moby_move_toward_point(moby, vars->aim, rate * 0.020000001f);
        } else {
            moby_move_hold_heading(moby);
        }
        break;
    case 5:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        shown = 0;
        if (moby_follow_spline_by_index(moby, vars->spline_index, vars->rate * 0.020000001f)) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 6:
        if (moby_get_jump_state_pal(moby)) {
            break;
        }
        shown = 0;
        fly_to_goal(moby, vars);
        if ((u8)at_goal(moby, vars)) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 7: {
        vu0_q old;
        s32 held;

        ((f32 *)&moby->rotation)[0] = angle_add_pal(((f32 *)&moby->rotation)[0], 0.08377581f);
        ((f32 *)&moby->rotation)[1] = angle_add_pal(((f32 *)&moby->rotation)[1], 0.22689281f);
        old = moby->position;
        add_to(&moby->position, &vars->vel);
        vars->vel = vu0_sub_z(vars->vel, vu0_float_x(vars->f114 * 0.00040000002f));
        held = moby->parent->collision != 0;
        if (held) {
            moby->parent->collision = 0;
            if (moby_get_motion_vars_pal(moby->parent)->part != NULL) {
                moby_get_motion_vars_pal(moby->parent)->part->f98 = 0;
            }
        }
        if (coll_test_line(&old, &moby->position, 0, moby, NULL) || coll_sphere_push(&moby->position, 0.7f, 0, moby)) {
            vars->vel = vector_reflect_off_plane(vars->vel, coll_normal);
            vars->vel = vu0_scale_xyz(vars->vel, vu0_const_x(0x3F19999A));
        }
        if ((u8)is_down(moby)) {
            func_00474368(moby, 8, -1);
        }
        if (held) {
            moby->parent->collision = moby->parent->cls->collision;
            if (moby_get_motion_vars_pal(moby->parent)->part != NULL) {
                moby_get_motion_vars_pal(moby->parent)->part->f98 = 0;
            }
        }
        break;
    }
    case 8: {
        vu0_q place;
        f32 ground;

        place = moby->position;
        ground = collision_ground_height(place, 0, moby, 0.5f, 32.0f);
        place = vu0_set_z(place, vu0_float_x(ground));
        place = vu0_add_z(place, vu0_const_x(0x3F800000));
        vector_spring_toward_position(&moby->position, &place, &vars->vel, 0.048f, 0.048f, 4.8f);
        if (distance(place, moby->position) < 0.05f) {
            func_00474368(moby, 1, -1);
        }
        break;
    }
    case 9:
        if (is_first(moby)) {
            vars->f4A4 = frames(rand_int_pal(0, 90));
        }
        shown = 0;
        if (timer_tick_pal(&vars->f4A4)) {
            flyer_reset(moby);
            spawn_effect_class_dispatch(&D_221280, moby, &moby->position, &moby->rotation, 0, 0, 0);
            vars->f4AC = 50;
            vars->f38F = 1;
            func_00474368(moby, 1, -1);
        }
        break;
    case 10:
        if (is_first(moby)) {
            vars->f4A4 = frames(rand_int_pal(30, 60));
        }
        moby_move_hold_heading(moby);
        if (timer_tick_pal(&vars->f4A4)) {
            func_L01_0055DD70(moby, &moby->position, &moby->rotation, 1, 2, 3, 37, 37, 0xFF8040, 0x8F1010);
        }
        break;
    case 11: {
        vu0_q old;

        if (is_first(moby)) {
            if (vars->f360 != NULL) {
                f32 angle, s, c, x, y;

                angle = heading(vars->f360->position, moby->position);
                SIN_COS(angle, s, c)
                y = -s;
                x = -c;
                vars->dir = vu0_set_xyz(vars->dir, vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0)));
            } else {
                vars->dir = vu0_scale_xyz(moby->fC0, vu0_const_x(0xBF800000));
            }
            vars->way = 0.0f;
            vars->dir = vu0_set_w(vars->dir, vu0_w_bits(0x45AFDF66));
            moby->f30 = 0xFF;
        }
        old = moby->position;
        add_to(&moby->position, &vars->dir);
        vars->way += length(vars->dir);
        {
        Damage damage;

        damage_record_init_level(&damage, moby, 0x800, vars->f34C);
        if (coll_test_line(&old, &moby->position, 0, moby, &damage) ||
            coll_test_sphere(&moby->position, 0, moby, &damage, 1.0f) || vars->way >= 40.0f || moby->state_frames > 100) {
            if (vars->f360 != NULL && ROOT(vars->f360) != NULL && ROOT(vars->f360)->cls_id == 0x23F7) {
                Handler *handler = class_vtable_get_pal(0x2682, 0, 0x28);

                if (handler != NULL && handler->f4 != NULL) {
                    handler->f4(moby, mp_player_from_moby(ROOT(vars->f360)), vars->f38E, 0, 0, 0);
                }
            }
            explosion_spawn(moby->position, 0, 15, 15, 15, 15, 30, 3, 0.6f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0,
                          0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                          *(vu0_q *)D_L00_00222390);
            sound_play_moby_pal(0, 0, moby);
            moby_break_into_pieces(moby, vars->f2E4, vars->f210, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23,
                          0, 3, 0, 0);
            func_00474368(moby, 12, -1);
        }
        }
        break;
    }
    case 12:
        flyer_die(moby);
        moby->f30 = 0x40;
        return;
    case 14:
    case 15:
        break;
    }
    flyer_post_update(moby);
    func_L01_003D7100(moby, shown);
    flyer_keep_above_floor(moby);
}
