/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q velocity;
    Moby *goal_moby;
    s32 *f14;
    f32 *f18;
    f32 wobble_frames;
    s32 f20;
    f32 f24;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x6A - 0x21];
    u16 state_frames;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    Moby *parent;
    s16 class_id;
    u8 fBE;
    u8 padBF;
    vu0_q fC0;
};

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
} Hit;

extern s32 D_00222518;
extern Hit collision_hit;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, void *);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick_pal(s32 *);
extern f32 math_sin(f32);
extern void moby_delete_pal(Moby *);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern s32 sound_play_class_at(s32, s32, Moby *, void *, s32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern void control_boss_shot_explode(Moby *, vu0_q *, f32, f32);
extern void circling_shot_draw_glow(Moby *);
extern f32 moby_target_distance_scaled(Moby *);

/* Marks the state as entered; whether it was not yet. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* The dot product of two vectors, in x. */
static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return sum[0];
}

/* The square root of the x of a vector. */
static __inline__ vu0_q root(vu0_q sum) {
    vu0_q saved[2];

    return vu0_sqrt(sum, saved);
}

/* The length of a vector, in x. */
static __inline__ vu0_q length(vu0_q v) {
    return root(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()));
}

/* A vector of the same direction with another length. */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* The same with the sum of the squares stored first. */
static __inline__ vu0_q resize_open(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_open_in(v, length, saved);
}

/* The way from one place to another. */
static __inline__ vu0_q between(const vu0_q *from, const vu0_q *to) {
    vu0_q start = *from;
    vu0_q way = *to;

    way = vu0_sub_xyz(way, start);
    return way;
}

/* The sum of two vectors. */
static __inline__ vu0_q sum_of(const vu0_q *a, const vu0_q *b) {
    return vu0_add_xyz(*a, *b);
}

/* A vector made one long. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The speed from which something comes to rest over a distance. */
static __inline__ f32 stopping_speed(f32 distance) {
    if (distance < 0.0f) {
        return sqrt_asm(distance * -2.0f * 30.0f);
    }
    return -sqrt_asm((distance + distance) * 30.0f);
}

/* Whether the last hit was on one of the switches that a shot sets off. */
static __inline__ s32 on_switch(Hit *hit) {
    Moby *moby = hit->moby;
    s32 valid = 0;

    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && (moby->class_id == 0x186D || moby->class_id == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Looks for something between two points and sets it off when it is a switch. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, Moby *moby) {
    s32 hit;

    player_mobys_restore_collision_except(-1);
    hit = coll_test_line(from, to, 0, moby, 0);
    if (hit) {
        if (on_switch(&collision_hit)) {
            Moby *other = collision_hit.moby;

            if ((u8)(other->state ^ 3) == 0) {
                func_00474368(other, 4, -1);
            }
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Whether the moby is above a point two below its owner. */
static __inline__ s32 is_above(Moby *moby, Moby *owner) {
    s32 above = 1;

    if (!(vec_z(owner->pos) - 2.0f < vec_z(moby->pos))) {
        above = 0;
    }
    return (u8)above;
}

/* Whether the flight is over: after a second it moves away from its goal, or it was called off. */
static __inline__ s32 is_over(Moby *moby, Vars *vars, vu0_q way) {
    s32 over = 0;

    if ((moby->state_frames > 50 && vu0_read_x(dot(way, vars->velocity)) < 0.0f) || *vars->f14 == 2) {
        over = 1;
    }
    return (u8)over;
}

/* Updates a shot that first circles round its owner, then flies to its goal, and flies straight on when it is called off;
 * it blows up at what it hits. */
void orbiting_shot_update_l15(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q way_on, work;          /* the way along the flight and the vector being worked on, in the first two states */

    switch (moby->state) {
    case 0: {
        vu0_q way;
        vu0_q side;
        vu0_q turn;
        vu0_q centre;
        vu0_q away;
        vu0_q ahead;
        vu0_q step;
        f32 distance;
        f32 speed;
        f32 forward;
        f32 round;
        s32 acc;

        centre = moby->parent->pos;
        centre = vu0_add_z(centre, vu0_const_x(0xBF800000));
        way = unit(vu0_sub_xyz(moby->pos, centre));
        way_on = vu0_scale_xyz(way, dot(way, vars->velocity));
        side = vars->velocity;
        side = vu0_sub_xyz(side, way_on);
        away = vu0_sub_xyz(centre, moby->pos);
        work = side;
        turn = vu0_cross_acc(work, way, work, acc);
        distance = vu0_read_x(root(vu0_sum_acc(vu0_mul(away, away), vu0_ones(), acc))) - 6.0f;
        vu0_store_x_star(&forward, length(way_on));
        speed = stopping_speed(distance) * (1.2f / 60.0f);
        math_approach(&forward, speed, 0.012f);
        work = vu0_resize_at(&way, forward);
        ahead = work;
        work = vu0_resize_at(&turn, math_sin(vars->wobble_frames / 50.0f) * 0.3f);
        step = vu0_add_xyz(side, work);
        vu0_store_x_star(&round, length(step));
        math_approach(&round, 0.3f, 0.004f);
        step = resize(step, round);
        vars->velocity = sum_of(&step, &ahead);
        moby->pos = vu0_add_xyz(moby->pos, vars->velocity);
        switch (*vars->f14) {
        case 1:
            if (rand_below_pal(4) == 0 && !(*vars->f18 > 1.5f) && !(*vars->f18 + 1.0f > moby_target_distance_scaled(moby)) &&
                !is_above(moby, moby->parent) &&
                !(vu0_read_x(dot(vu0_sub_xyz(moby->pos, moby->parent->pos), moby->parent->fC0)) < 0.0f)) {
                f32 height = moby_target_distance_scaled(moby);

                *vars->f18 = fmax_asm(*vars->f18, height);
                func_00474368(moby, 1, -1);
            }
            break;
        case 2:
            func_00474368(moby, 2, -1);
            break;
        }
        break;
    }
    case 1: {
        way_on = between(&moby->pos, &vars->goal_moby->pos);
        work = way_on;
        if (is_over(moby, vars, work)) {
            func_00474368(moby, 2, -1);
        } else {
            vu0_q next;
            vu0_q step;
            f32 height;

            work = vu0_add_z(work, vu0_const_x(0x3ECCCCCD));
            height = vec_z(work);
            if (height < -1.0f) {
                work = vu0_add_z(work, vu0_float_x(height * 0.5f));
            }
            work = resize(work, 0.6f);
            step = resize_open(vu0_sub_xyz(work, vars->velocity), 0.012f);
            vars->velocity = vu0_add_xyz(vars->velocity, step);
            next = vu0_add_xyz(moby->pos, vars->velocity);
            if (trace(&moby->pos, &next, moby)) {
                control_boss_shot_explode(moby, &moby->pos, 1.5f, vars->f24);
                sound_play_class_at(30, 0, moby, 0, 0x260B);
                moby_delete_pal(moby);
                return;
            }
            moby->pos = next;
            height = moby_target_distance_scaled(moby);
            *vars->f18 = fmax_asm(*vars->f18, height);
        }
        break;
    }
    case 2: {
        vu0_q next;

        if (entered(moby)) {
            vars->f20 = rand_int_pal(90, 90);
        }
        next = vu0_add_xyz(moby->pos, vars->velocity);
        if (trace(&moby->pos, &next, moby)) {
            control_boss_shot_explode(moby, &moby->pos, 0.0f, 0.0f);
            sound_play_class_at(30, 0, moby, 0, 0x260B);
            moby_delete_pal(moby);
            return;
        }
        if (timer_tick_pal(&vars->f20)) {
            moby_delete_pal(moby);
            return;
        }
        moby->pos = next;
        break;
    }
    }
    callback_list_append_pal(&D_00222518, circling_shot_draw_glow, moby);
    moby->state_frames++;
}
