/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0xC0];
    f32 fC0;
    f32 fC4;
    f32 fC8;
    u8 padCC[0xD8 - 0xCC];
    f32 fD8;
    f32 fDC;
    u8 padE0[0x104 - 0xE0];
    f32 turn_rate_scale;
} Turning;

typedef struct {
    u8 pad0[0xD0];
    vu0_q anchor;
    u8 padE0[0x248 - 0xE0];
    f32 speed_per_second;
    f32 f24C;
    f32 f250;
    u8 pad254[0x25C - 0x254];
    f32 f25C;
} Leader;

typedef struct {
    vu0_q q;
} Point;

typedef struct {
    u8 pad0[0x54];
    f32 f54;
    u8 pad58[0x60 - 0x58];
    s32 f60;
    s32 f64;
    u8 pad68[0x11C - 0x68];
    f32 f11C;
    u8 pad120[0x180 - 0x120];
    vu0_q velocity;
    u8 pad190[0x2A0 - 0x190];
    Moby *leader;
    u8 pad2A4[4];
    s32 history_timer;
    f32 blend;
    u8 pad2B0[4];
    f32 f2B4;
    f32 f2B8;
    f32 f2BC;
    vu0_q goal_point;
    vu0_f4 positions[5];
    vu0_f4 axes[5];
} Vars;

struct Moby {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 state;
    u8 pad21[0x6A - 0x21];
    u16 age;
    u8 pad6C[0xAC - 0x6C];
    void *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 fF0;
    f32 pitch;
    f32 yaw;
};

extern s32 flyer_follower_init(Moby *);
extern s32 flyer_follower_handle_damage(Moby *);
extern void moby_motion_set_speed_params(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern void moby_move_to_point_facing(Moby *, vu0_q, vu0_q, f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_approach_accel_pal(f32 *, f32, f32 *, s32, f32, f32, f32);
extern void func_L01_005AC970(Moby *, s32, s32);

/* The xyz dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q weight, sum;
    f32 x;

    weight = vu0_ones();
    sum = vu0_sum_slot_xyz(vu0_mul(a, b), weight, &saved[0]);
    x = vu0_read_x(sum);
    saved[0] = sum;
    return x;
}

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q weight = vu0_ones();

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), weight), saved));
}

/* The length of v on the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Sets two points to one place. */
static __inline__ void set_both(vu0_q *a, vu0_q *b, const vu0_q *v) {
    *a = *v;
    *b = *a;
}

/* a - b */
static __inline__ vu0_q difference(const vu0_q *a, const vu0_q *b) {
    vu0_q start = *b;
    return vu0_sub_xyz(*a, start);
}

/* Sets v to the direction from b to a. */
static __inline__ void set_direction(vu0_q *v, const vu0_q *a, const vu0_q *b) {
    vu0_q *axis = v;

    *v = difference(a, b);
    vu0_normalize(axis);
}

/* The vector at v scaled to length 1. */
static __inline__ void normalize(vu0_q *v) {
    vu0_normalize(v);
}

/* Updates an object that follows another one: speeds, the point it moves to (a fixed distance beside the leader's line in
 * state 4, its own place in state 5), the turn into the direction it moved, and a short history of places and axes. */
void flyer_follower_update(Moby *moby) {
    Vars *vars = moby->vars;

    if (vars == 0) {
        return;
    }
    if (moby->state == 0) {
        flyer_follower_init(moby);
        return;
    }
    if (flyer_follower_handle_damage(moby) && moby->state == 1 && vars->leader != 0) {
        Leader *leader_vars = vars->leader->vars;
        f32 spin = leader_vars->f24C * 0.00040000002f;
        f32 speed = leader_vars->f250 * 0.020000001f;

        vars->f54 = leader_vars->f25C;
        moby_motion_set_speed_params(moby, spin, spin, speed, speed, 0.0f, 0.0f, speed);
        if (vars->leader != 0) {
            vu0_q goal, next, old;
            Point step;
            f32 rate;

            old = moby->position;
            next = vu0_add_xyz(old, vars->velocity);
            goal = vars->leader->position;
            rate = leader_vars->speed_per_second * 0.020000001f;
            if (vars->leader->state == 4 || vars->leader->state == 5) {
                vars->blend += 0.083333336f;
                if (vars->blend > 1.0f) {
                    vars->blend = 1.0f;
                }
            } else {
                vars->blend -= 0.083333336f;
                if (vars->blend < 0.0f) {
                    vars->blend = 0.0f;
                }
            }
            if (vars->leader->state == 4) {
                vu0_q dir;
                vu0_q offset, gap;
                f32 along, far;

                set_direction(&dir, &leader_vars->anchor, &vars->leader->position);
                along = dot(dir, vu0_sub_xyz(vars->leader->position, moby->position));
                offset = vu0_to_quad(vu0_sub_xyz(vu0_add_xyz(moby->position, vu0_scale_xyz(dir, vu0_float_x(along))), vars->leader->position));
                gap = vu0_from_quad(offset);
                far = length(gap);
                if (far > 0.05f) {
                    vu0_resize_into(gap, vu0_from_quad(offset), far - 0.05f);
                }
                goal = vu0_add_xyz(gap, vars->leader->position);
                if (length(vu0_sub_xyz(goal, moby->position)) < vars->f11C) {
                    vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F59999A));
                    vars->f11C *= 0.85f;
                }
                next = vars->goal_point;
            } else if (vars->leader->state == 5) {
                set_both(&goal, &next, &vars->goal_point);
            }
            moby_move_to_point_facing(moby, goal, next, rate);
            vars->f64 &= ~0x100000;
            step.q = vu0_sub_xyz(moby->position, old);
            if (vars->leader->state == 4) {
                if (vars->leader->age < 60) {
                    vu0_q to;

                    normalize(&step.q);
                    set_direction(&to, &vars->goal_point, &moby->position);
                    step.q = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(to, step.q), vu0_float_x(vars->leader->age / 50.0f)), step.q);
                } else {
                    step.q = vu0_sub_xyz(vars->goal_point, moby->position);
                }
            }
            if (length(step.q) > 0.01f) {
                f32 yaw = math_atan2_pal(vec_x(step.q), vec_y(step.q));
                f32 pitch = -math_atan2_pal(length_xy(step.q), ((f32 *)&step.q)[2]);
                Turning *t = (Turning *)&vars->f60;

                if (fabs_asm(angle_approach_accel_pal(&moby->pitch, pitch, &vars->f2B4, 0, t->fC0, t->fC4, t->fC8 * t->turn_rate_scale)) < 0.017453292f && t->fD8 < t->fC4) {
                    moby->pitch = pitch;
                    vars->f2B4 = 0.0f;
                }
                if (fabs_asm(angle_approach_accel_pal(&moby->yaw, yaw, &vars->f2B8, 0, t->fC0, t->fC4, t->fC8 * t->turn_rate_scale)) < 0.017453292f && t->fDC < t->fC4) {
                    moby->yaw = yaw;
                    vars->f2B8 = 0.0f;
                }
            }
        }
        if (++vars->history_timer >= 8) {
            s32 i = 4;
            vu0_q *basis = moby->basis;

            vars->history_timer = 0;
            for (; i > 0; i--) {
                *(vu0_q *)&vars->positions[i] = *(vu0_q *)&vars->positions[i - 1];
                *(vu0_q *)&vars->axes[i] = *(vu0_q *)&vars->axes[i - 1];
            }
            *(vu0_q *)&vars->positions[0] = moby->position;
            *(vu0_q *)&vars->axes[0] = basis[1];
        }
        while (vars->f2BC > 1.0f) {
            vars->f2BC -= 1.0f;
        }
        func_L01_005AC970(moby, 4, -1);
    }
}
