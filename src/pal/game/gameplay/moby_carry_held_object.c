/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x40];
    vu0_q forward;
    u8 pad50[0x261D];
    u8 is_local;
    u8 pad266E[0x7B2];
    f32 health;
    u8 pad2E24[0xCC];
    Moby *moby;
    u8 pad2EF4[0x20];
    s32 team;
} Hero;

typedef struct {
    Moby *held;
    s32 f4;
    s32 f8;
    Hero *hero;
    f32 length;
    f32 radius;
    u8 pad18[0x15];
    u8 f2D;
    u8 pad2E[0x12];
    vu0_q center;
} Vars;

typedef struct {
    u8 pad0[0x40];
    vu0_q velocity;
} HeldVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[3];
    u8 alpha;
    u8 pad24[0xD];
    u8 f31;
    u8 pad32[0x7A];
    void *vars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[0x32];
    f32 angle[4];
};

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    s32 unk1C;
    vu0_q position;
} Hit;

extern s32 is_online_game;
extern Hit coll_hit;
extern Moby *coll_hit_moby[];
extern vu0_q coll_hit_point;

extern s32 weapon_can_damage_moby(s32, Moby *, s32);
extern void mine_launcher_detonate_held(Moby *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 coll_sphere_push(vu0_q *, s32, void *, f32);
extern f32 angle_wrap_floor(f32);
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern s32 func_00478000(Moby *);

/* Puts a point at an offset from another one. */
static __inline__ void put_beside(vu0_q *out, vu0_q from, vu0_q offset) {
    *out = vu0_add_xyz(from, offset);
}

/* v the other way round. */
static __inline__ vu0_q flip(vu0_q v) {
    return vu0_scale_xyz(v, vu0_lit_x(-1.0f));
}

/* v scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The square of a vector's length. */
static __inline__ f32 length2_of(vu0_q v) {
    vu0_q saved[2];

    saved[0] = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* Whether a vector is longer than a limit, given as its square. */
static __inline__ s64 longer(vu0_q v, f32 limit) {
    s64 r = 1;

    if (!(limit < length2_of(v))) {
        r = 0;
    }
    return r;
}

/* Whether the carried object passes through another one. */
static __inline__ s32 passes(Moby *moby, Moby *other) {
    Vars *vars = moby->vars;
    s32 r = 0;

    if (other->class_id == 0x1388 || other->class_id == 0x15EE || other->class_id == 0x2094 || other->class_id == 0x2075 ||
        other->class_id == 0x268B || other->class_id == 0x10C3 || other->class_id == 0x253A || other->class_id == 0x261F ||
        other->class_id == 0x2628 || other->class_id == 0x1A27 || other == vars->hero->moby) {
        r = 1;
    }
    return (u8)r;
}

static __inline__ void set_angles(f32 *angle, f32 x, f32 y, f32 z) {
    angle[0] = x;
    angle[1] = y;
    angle[2] = z;
}

/* Carries the held object in front of its holder: keeps it out of walls and other objects and lets it spin. */
s32 moby_carry_held_object(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q m[4];
    vu0_q p2, p3, p4;
    vu0_q front, back;
    vu0_q center, forward, offset;
    Moby *held;
    Hero *hero;
    HeldVars *held_vars;
    f32 reach;

    if (vars->held != 0 && vars->held->class_id != 0x1099) {
        vars->held = 0;
    } else if ((held = vars->held) != 0) {
        moby_joint_world_matrix_pal(moby, 1, m);
        moby_joint_world_position_pal(moby, 2, &p2);
        moby_joint_world_position_pal(moby, 3, &p3);
        moby_joint_world_position_pal(moby, 4, &p4);
        if (moby->alpha < 0x40) {
            held->alpha = 0;
        } else if (vars->f2D == 0) {
            held->alpha = 0x80;
        }
        forward = vars->hero->forward;
        center = m[3];
        center = vu0_add_xyz(center, vu0_scale_xyz(vu0_scale_xyz(flip(m[1]), vu0_load_x(vars->length)), vu0_lit_x(1.5f)));
        put_beside(&front, center, vu0_scale_xyz(forward, vu0_lit_x(2.5f)));
        put_beside(&back, center, flip(forward));
        reach = vars->radius + 0.04f;
        if (coll_test_line(&front, &back, 0x82, vars->hero, 0)) {
            vu0_q push = vu0_scale_xyz(forward, vu0_float_x(reach));

            center = vector_lerp(vars->center, vu0_add_xyz(coll_hit_point, push), 0.5f);
        }
        if (coll_test_line(&front, &back, 1, moby, 0)) {
            const Hit *hit = &coll_hit;

            if (hit->moby != 0 && hit->moby->class_id == 0x1099) {
                center = vector_lerp(vars->center, vu0_add_xyz(hit->position, vu0_scale_xyz(forward, vu0_float_x(reach))), 0.5f);
            }
        }
        if (coll_sphere_push(&held->position, 0x81, held, reach)) {
            Moby *other = coll_hit_moby[0];

            hero = vars->hero;
            if (other != 0 && !func_00478000(other) && !passes(moby, other)) {
                if (weapon_can_damage_moby(hero->team, other, 0) && moby->f31 && hero->health > 0.0f &&
                    (is_online_game != 1 || (vars->hero != 0 && vars->hero->is_local))) {
                    mine_launcher_detonate_held(moby);
                    return 0;
                }
            }
            if (other == 0 || !passes(moby, other) || vars->hero->moby == other) {
                vu0_q away = unit_of(vu0_sub_xyz(center, coll_hit_point));

                away = vu0_scale_xyz(away, vu0_float_x(reach));
                center = vector_lerp(center, vu0_add_xyz(coll_hit_point, away), 0.5f);
                held->position = vector_lerp(center, held->position, 0.5f);
            }
        }
        vars->center = center;
        held_vars = held->vars;
        if (longer(held_vars->velocity, 0.0016000002f) & 0xFF) {
            held_vars->velocity = vu0_resize_copy(held_vars->velocity, 0.040000003f);
        }
        offset = vu0_scale_xyz(vu0_sub_xyz(center, held->position), vu0_const_x(0x3E19999A));
        held_vars->velocity = vu0_add_xyz(held_vars->velocity, offset);
        if (length_of(offset) < 2.0f) {
            held->position = center;
        } else {
            held->position = vu0_add_xyz(held->position, held_vars->velocity);
        }
        set_angles(held->angle, angle_wrap_floor(held->angle[0] + 0.075f), angle_wrap_floor(held->angle[0] + 0.075f), angle_wrap_floor(held->angle[2] + 0.075f));
        return 1;
    }
    return 0;
}
