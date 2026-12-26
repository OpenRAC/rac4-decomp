/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
    vu0_q pad30;
    vu0_q up;
    u8 pad50[0x266D - 0x50];
    u8 is_local;
} Player;

typedef struct {
    vu0_q point;
    vu0_q normal;
    vu0_q way;
    vu0_q place;
    u8 pad40[8];
    s32 ground_found;
    u8 pad4C[8];
    Player *player;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
} Moby;

typedef struct {
    vu0_q point;
    vu0_q pad10;
    vu0_q normal;
} Hit;

typedef struct {
    void (*run)(s32);
} Hook;

typedef struct {
    vu0_q q;
} Point;

extern Hit collision_hit_point;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern Hook *class_vtable_get(s32, s32, s32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void up_vector_on_magnetic_surface(Player *, vu0_q *, vu0_q *);

/* A direction made four units long. */
static __inline__ vu0_q by_four(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0x40800000));
}

/* A vector made one long. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* The same, stored. */
static __inline__ void unit_at(vu0_q *to, vu0_q v) {
    *to = v;
    vu0_normalize(to);
}

/* A direction turned a fifth of the way to another. */
static __inline__ vu0_q turned(vu0_q from, vu0_q to) {
    vu0_normalize(&to);
    return vector_lerp(from, to, 0.2f);
}

/* The square of a length. */
static __inline__ f32 squared(vu0_q v) {
    vu0_q saved[2];
    return vec_x(saved[0] = vu0_sum_slot_xyz(vu0_mul(v, v), vu0_ones(), saved));
}

/* The product of two directions. */
static __inline__ f32 product(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    return vec_x(saved[0] = vu0_sum_xyz(vu0_mul(a, b), vu0_ones()));
}

/* A direction made 1.2 units long: how far
 * the point stands above the ground. */
static __inline__ vu0_q by_lift(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0x3F99999A));
}

/* Find the ground under a moby that rides on a player: a test along the player's up direction, with the point and
 * the normal eased towards the ones that were hit, and the way from the eye to them. Without a hit it stays where it
 * is. Returns whether the ground was found and may be used. */
s32 thrown_shield_weapon_find_ground(Moby *moby, vu0_q eye) {
    Vars *vars = moby->vars;
    s32 valid, hit;
    vu0_q place, lift, up;
    Point from, to;
    Hook *hook;

    place = moby->position;
    place = vu0_add_xyz(place, by_four(vars->player->f20));
    lift = by_lift(vars->player->up);
    valid = 0;
    hit = 0;
    from.q = vu0_add_xyz(place, by_four(vars->player->up));
    to.q = vu0_sub_xyz(place, by_four(vars->player->up));
    hook = class_vtable_get(0x260A, 0, 4);
    if (hook) {
        hook->run(0);
    }
    if (coll_test_line(&from.q, &to.q, 0x82, 0, 0) != 0) {
        hit = 1;
        valid = 1;
        vars->place = vu0_add_xyz(collision_hit_point.point, lift);
        if (moby->state == 0) {
            vu0_q normal;
            unit_at(&normal, collision_hit_point.normal);
            vars->normal = normal;
            vars->point = collision_hit_point.point;
        } else {
            vu0_q point = vu0_add_xyz(collision_hit_point.point, vu0_scale_xyz(vars->normal, vu0_const_x(0x3E99999A)));
            vu0_q off = vu0_sub_xyz(point, place);
            if (squared(off) < 12.0f) {
                vars->normal = turned(vars->normal, collision_hit_point.normal);
                vars->point = vector_lerp(vars->point, point, 0.5f);
            } else {
                vars->normal = vars->player->up;
                from.q = eye;
                to.q = place;
                if (coll_test_line(&from.q, &to.q, 0x82, 0, 0) != 0) {
                    vars->point = collision_hit_point.point;
                } else {
                    vars->point = place;
                }
                valid = 0;
            }
        }
        {
            vu0_q way;
            vars->way = vu0_sub_xyz(vu0_add_xyz(vars->point, by_lift(vars->player->up)), eye);
            way = vars->way;
            vu0_normalize(&way);
        }
    }
    up_vector_on_magnetic_surface(vars->player, &vars->point, &up);
    if (!hit) {
        vars->ground_found = 0;
    } else if (product(vars->normal, up) <= 0.9f) {
        vars->ground_found = 0;
    } else {
        vars->ground_found = 1;
    }
    if (hook) {
        hook->run(1);
    }
    if (!valid) {
        vu0_q way = unit_of(vu0_sub_xyz(place, *&eye));
        vars->place = vu0_add_xyz(place, lift);
        vars->way = way;
    }
    return vars->player->is_local ? valid : 0;
}
