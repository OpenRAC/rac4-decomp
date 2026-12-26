/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x34];
    u16 mode_bits;
} ShotMoby;

typedef struct {
    u8 pad000[0x2B0];
    vu0_q velocity;
} TargetVars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x6A - 0x21];
    s16 state_frames;
    u8 pad6C[0xAC - 0x6C];
    void *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[2];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 pad0[4];
    Moby *target_moby;
} SquadOrder;

typedef struct {
    u8 pad000[0x320];
    Moby *target_moby;
    u8 pad324[0x67A - 0x324];
    u8 has_fired;
    u8 pad67B[0x6AA - 0x67B];
    s16 f6AA;
    u8 pad6AC[0x6BC - 0x6AC];
    SquadOrder *order;
    u8 pad6C0[0x6CC - 0x6C0];
    ShotMoby *held_shot;
    u8 pad6D0[0x10];
    vu0_q last_aim;
} SquadBotVars;

typedef struct {
    u8 pad000[0x78];
    f32 f78;
    u8 pad07C[0xE4 - 0x7C];
    f32 fE4;
    u8 pad0E8[0x120 - 0xE8];
    vu0_q velocity;
} MobyMotion;

extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 ballistic_launch_speed(vu0_q, vu0_q, f32 *, f32, f32);
extern MobyMotion *moby_get_motion_vars_pal(Moby *);
extern void moby_delete_pal(void *);
extern void moby_update_bounds(void *);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern ShotMoby *moby_201c_spawn(vu0_q *, vu0_q *, Moby *, s32, s32, vu0_q *);
extern ShotMoby *bot_projectile_spawn(Moby *, vu0_q *, vu0_q *, s32, f32, f32, vu0_q *);
extern void squad_bot_say_ordered_shot_line(Moby *);
extern vu0_q squad_bot_get_muzzle_position(Moby *, s32);
extern f32 squad_item_get_bonus(s32);

/* The square of the distance between two points on the ground. */
static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q d = vu0_sub_xyz(a, b);

    saved[0] = vu0_sum_xy(vu0_mul(d, d));
    return vu0_read_x(saved[0]);
}

/* A vector moved on by a part of another one. */
static __inline__ vu0_q ahead(vu0_q from, vu0_q way, vu0_q part) {
    vu0_q step = vu0_scale_xyz(way, part);

    return vu0_add_xyz(from, step);
}

/* The point of a circle on the ground at an angle. */
static __inline__ vu0_q on_circle(f32 angle, f32 radius) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);
    f32 x, y;

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    y = pair[0] * radius;
    x = pair[1] * radius;
    return vu0_join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0));
}

/* Stores a vector. */
static __inline__ void put(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Keeps the point a trooper has aimed at. */
static __inline__ void set_last(Moby *moby, vu0_q v) {
    put(&((SquadBotVars *)moby->vars)->last_aim, v);
}

/* Sets the z of a vector. */
static __inline__ void put_z(vu0_q *v, vu0_q z) {
    *v = vu0_set_z(*v, z);
}

/* Sets the z of a vector from a float in memory. */
static __inline__ void put_height(vu0_q *v, const f32 *z) {
    *v = vu0_set_z(*v, vu0_load_x(*z));
}

/* Holds the z of a vector below a limit. */
static __inline__ void limit_z(vu0_q *v, vu0_q z) {
    *v = vu0_min_z(*v, z);
}

/* Points a reference at an object. */
static __inline__ void refer(Moby **to, Moby *moby) {
    *to = moby;
}

/* What the trooper's gun does at an event: 0 aims and makes the shot, 2 lets it go, 4 takes it away. The offset of the
 * aim is read before it is set, as on the disc (the lqc2 from sp+0x50): only its w is left. */
s32 squad_bot_projectile_event(Moby *moby, s32 event) {
    SquadBotVars *vars = moby->vars;
    vu0_q dir, muzzle, aim, offset, step;

    if (event == 0) {
        vars->f6AA = 0x96;
        if (vars->held_shot == 0) {
            f32 reach, height;
            Moby *target;
            MobyMotion *body;

            muzzle = squad_bot_get_muzzle_position(moby, 0);
            reach = 1.0f;
            if (moby->state == 0xC && vars->order != 0 && vars->order->target_moby != 0) {
                refer(&target, vars->order->target_moby);
            } else {
                refer(&target, vars->target_moby);
            }
            body = moby_get_motion_vars_pal(target);
            if (body != 0) {
                reach = body->f78;
                aim = ahead(target->position, body->velocity, vu0_const_x(0x42495555));
                put_height(&aim, &body->fE4);
            } else if (target != 0) {
                if (target->class_id == 0x2722 && target->vars != 0) {
                    aim = ahead(target->position, ((TargetVars *)target->vars)->velocity, vu0_const_x(0x42495555));
                    height = collision_ground_height(aim, 0, 0, 0.5f, 32.0f);
                    aim = vu0_set_z(aim, vu0_float_x(height));
                } else {
                    aim = target->position;
                }
            } else {
                step = vu0_scale_xyz(moby->fC0, vu0_const_x(0x41200000));
                aim = vu0_add_xyz(moby->position, step);

            }
            step = vu0_resize_copy(vu0_sub_xyz(moby->position, vars->last_aim), reach);
            aim = vu0_add_xyz(aim, step);
            if (moby->state != 0xC) {
                f32 radius = rand_range_pal(0.0f, distance2_xy(muzzle, aim) / 200.0f);

                offset = vu0_set_xyz(offset, on_circle(rand_angle_pal(), radius));
                aim = vu0_add_xyz(aim, offset);
            }
            set_last(moby, aim);
            dir = vu0_resize_copy_xy(vu0_sub_xyz(aim, moby->position), 0.6f);
            height = ballistic_launch_speed(muzzle, aim, 0, 0.6f, -0.004f);
            put_z(&dir, vu0_float_x(height));
            limit_z(&dir, vu0_const_x(0x3DF5C290));
            if (moby->state == 0xC) {
                vars->held_shot = moby_201c_spawn(&muzzle, &dir, moby, 0, 1, &aim);
            } else {
                vars->held_shot = bot_projectile_spawn(moby, &muzzle, &dir, 1, 0.004f, squad_item_get_bonus(3), &aim);
            }
            if (vars->held_shot != 0) {
                vars->held_shot->mode_bits |= 2;
                moby_attach_to_joint(moby, vars->held_shot, 1, 0);
                vars->held_shot->mode_bits |= 0x100;
                moby_update_bounds(vars->held_shot);
            }
        }
    } else if (event == 2) {
        if (vars->held_shot != 0) {
            vars->held_shot->mode_bits &= ~2;
            vars->held_shot->mode_bits &= ~0x104;
            vars->has_fired = 1;
            moby->state_frames = 0;
            squad_bot_say_ordered_shot_line(moby);
            vars->held_shot = 0;
        }
    } else if (event == 4) {
        if (vars->held_shot != 0) {
            moby_delete_pal(vars->held_shot);
            vars->held_shot = 0;
        }
    }
    return 1;
}
