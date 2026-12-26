/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 f0;
    u8 pad1;
    u8 f2;
    u8 pad3[9];
    f32 fC;
} Clip;

typedef struct {
    u8 pad0[0x18];
    Clip **f18;
} Sequence;

typedef struct {
    u8 pad0[0x48];
    Sequence *sequences[1];
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Class *class_data;
    u8 pad28[0x48 - 0x28];
    f32 anim_speed;
    u8 pad4C[8];
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0xBC - 0x56];
    s16 class_id;
} Moby;

typedef struct {
    u8 pad0[0x30];
    u8 f30;
    u8 f31;
    u8 f32_;
    u8 pad33[0x5C - 0x33];
    Moby *held_moby;
    u8 pad60[0x78 - 0x60];
    f32 f78;
    u8 pad7C[0xCC - 0x7C];
    f32 landing_speed;
    f32 move_yaw;
    f32 facing_yaw;
    f32 move_yaw_speed;
    f32 facing_yaw_speed;
    u8 padE0[4];
    f32 ground_height;
    s32 ground_material;
    u8 padEC[4];
    s32 grounded_frames;
    s32 airborne_frames;
    f32 liquid_depth;
    u8 padFC[0x120 - 0xFC];
    vu0_q velocity;
} Motion;

typedef struct {
    s32 flags;
    u8 pad4[0xC];
    u8 still_frames;
    u8 pad11[3];
    u8 phase;
    u8 pad15[0x28 - 0x15];
    f32 min_height;
    f32 ground_deceleration;
    s32 sinking_material_mask;
    f32 rise_gravity;
    f32 fall_gravity;
    u8 pad3C[0x50 - 0x3C];
    f32 apex_anim_time;
    f32 landing_anim_time;
    f32 air_drag;
    u8 pad5C[4];
    u16 f60;
} Jump;

extern Jump *moby_get_reaction_vars(Moby *);
extern Motion *moby_get_motion_vars_pal(Moby *);
extern f32 moby_compute_anim_time(Moby *);
extern f32 moby_get_time_scale(Moby *);
extern f32 math_approach(f32 *, f32, f32);
extern s32 moby_motion_collide(Moby *, Motion *, s32);
extern void angle_approach_accel_pal(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void moby_motion_find_ground(Moby *, Motion *, vu0_q *, f32);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 math_atan2_pal(f32, f32);

static __inline__ vu0_q length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_mul(v, v));

    return vu0_sqrt_into(sum, saved, sum);
}

static __inline__ vu0_q length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xyz(vu0_square(v), vu0_ones());

    return vu0_sqrt_into(sum, saved, sum);
}

static __inline__ vu0_q square_xy(vu0_q v) {
    vu0_q saved[2];

    saved[0] = vu0_sum_xy(vu0_square(v));
    return saved[0];
}

static __inline__ f32 heading(vu0_q v) {
    return angle_add_pal(math_atan2_pal(vec_x(v), vec_y(v)), 3.1415927f);
}

/* Whether the moby has come down to the ground below it. */
static __inline__ s32 touches(Moby *moby, Motion *motion) {
    return vu0_lane_z(moby->position) <= motion->ground_height;
}

static __inline__ s32 above(Moby *moby, Motion *motion) {
    return vec_z(moby->position) - motion->f78 > motion->ground_height;
}

/* Slows the motion along the ground and stops it upwards. */
static __inline__ void slow(Motion *motion, Jump *jump) {
    f32 speed;

    vu0_store_x(&speed, length_xy(motion->velocity));
    math_approach(&speed, 0.0f, jump->ground_deceleration);
    motion->velocity = vu0_resize_xy(&motion->velocity, speed);
    motion->velocity = vu0_set_z(motion->velocity, vu0_const_x(0));
}

static __inline__ void put_down(Moby *moby, Motion *motion) {
    moby->position = vu0_set_z(moby->position, vu0_load_x(motion->ground_height));
}

static __inline__ void put_on_ground(Moby *moby, Motion *motion) {
    moby->position = vu0_set_z(moby->position, vu0_float_x(motion->ground_height));
}

static __inline__ void move_by(Moby *moby, vu0_q step) {
    moby->position = vu0_add_xyz(moby->position, step);
}

static __inline__ s32 outside(vu0_q v, f32 floor) {
    s32 out = 0;

    if (vec_z(v) < floor || vec_x(v) < 2.0f || vec_x(v) > 1021.0f || vec_y(v) < 2.0f || vec_y(v) > 1021.0f || vec_z(v) < 2.0f
        || vec_z(v) > 1021.0f) {
        out = 1;
    }
    return out;
}

static __inline__ s32 has(Jump *jump, s32 flag) {
    return jump->flags & flag;
}

/* Moves a jumping moby by one tick (gravity, turning, ground, animation rate) and returns bits
   saying why the jump ended: 1 destroy, 2 ended, 4 touched down or was pushed. */
s32 moby_step_jump(Moby *moby) {
    Jump *reaction;
    Motion *motion;
    Clip *clip;
    s32 result = 0;
    f32 time;
    f32 rate;
    f32 speed;
    f32 amount;
    f32 left;
    f32 limit;
    vu0_q step;

    reaction = moby_get_reaction_vars(moby);
    if (!reaction) {
        return 2;
    }
    motion = moby_get_motion_vars_pal(moby);
    if (!motion) {
        return 2;
    }
    clip = *moby->class_data->sequences[moby->anim_id]->f18;
    time = moby_compute_anim_time(moby);
    if (motion->f32_ >= 5) {
        if (reaction->f60) {
            return 3;
        }
        if (!clip) {
            return 3;
        }
        if (clip->f0 < 5) {
            return 3;
        }
    }
    if (moby_get_time_scale(moby) == 0.0f) {
        moby->anim_speed = 0.0f;
        if (motion->held_moby) {
            motion->held_moby->anim_speed = 0.0f;
        }
        return 2;
    }
    if ((motion->f30 || motion->f32_ >= 5) && motion->f32_ >= 3) {
        f32 pull = reaction->phase == 0 ? reaction->rise_gravity : reaction->fall_gravity;

        motion->velocity = vu0_sub_z(motion->velocity, vu0_float_x(pull));
    }
    vu0_store_here(speed, length_xy(motion->velocity));
    amount = 0.020000001f;
    limit = reaction->air_drag;
    if (reaction->phase >= 2) {
        amount = 0.0f;
    }
    math_approach(&speed, amount, limit);
    motion->velocity = vu0_resize_xy(&motion->velocity, speed);
    if (moby_motion_collide(moby, motion, 1)) {
        result = 4;
        motion->velocity = vu0_min_z(motion->velocity, vu0_float_x(clip->fC * 0.020000001f));
    }
    move_by(moby, motion->velocity);
    if (motion->f32_ >= 3) {
        f32 yaw;

        if (vu0_read_x(square_xy(motion->velocity)) > 0.00040000005f) {
            yaw = heading(motion->velocity);
        } else {
            yaw = motion->facing_yaw;
        }
        angle_approach_accel_pal(&motion->move_yaw, yaw, &motion->move_yaw_speed, 0.020106195f, 0.020106195f, 12.566371f, 0);
        angle_approach_accel_pal(&motion->facing_yaw, yaw, &motion->facing_yaw_speed, 0.020106195f, 0.020106195f, 12.566371f, 0);
    }
    moby_motion_find_ground(moby, motion, &moby->position, 0.0f);
    rate = moby->anim_speed;
    if (reaction->apex_anim_time >= 0.0f) {
        switch (reaction->phase) {
        case 0:
            amount = fabsf(vu0_lane_z(motion->velocity) / reaction->rise_gravity);
            if (amount > 2.0f) {
                left = (reaction->apex_anim_time - time) * 2.0f;
                rate = left / amount;
            } else {
                rate = 1.0f;
            }
            if (vu0_lane_z(motion->velocity) < 0.0f) {
                reaction->phase = 1;
            }
            break;
        case 1:
            if (reaction->landing_anim_time <= time) {
                rate = 0.0f;
            } else {
                f32 first, second;
                f32 half = reaction->fall_gravity * -0.5f;
                s32 roots = quadratic_solve(&first, &second, half, vu0_lane_z(motion->velocity) - half, vu0_lane_z(moby->position) - motion->ground_height);

                amount = 60.0f;
                if (roots > 0 && first > 0.0f && first < amount) {
                    amount = first;
                }
                amount = amount < 0.0001f ? 0.0001f : amount;
                left = (reaction->landing_anim_time - time) * 2.0f;
                rate = left / amount;
                rate = rate > 2.0f ? 2.0f : rate;
                rate = rate < 0.0f ? 0.0f : rate;
            }
            if (motion->ground_height > 0.0f && (u8)touches(moby, motion)) {
                reaction->phase = 2;
                result |= 4;
                put_down(moby, motion);
                motion->landing_speed = vec_z(motion->velocity) * 1.5f;
                slow(motion, reaction);
            }
            if (vu0_lane_z(motion->velocity) < -0.6f) {
                result |= 2;
            }
            break;
        case 2:
            rate = 1.0f;
            if ((u8)above(moby, motion)) {
                result |= 2;
            } else {
                put_on_ground(moby, motion);
                vu0_store_x(&motion->landing_speed, length_xyz(motion->velocity));
                slow(motion, reaction);
            }
            if ((moby->anim_flags & 2) || (clip && clip->f2 && clip->f2 <= time)) {
                result |= 2;
            }
            break;
        }
    } else {
        if (motion->ground_height > 0.0f && (u8)touches(moby, motion)) {
            reaction->phase = 2;
            result |= 4;
            put_down(moby, motion);
            motion->landing_speed = vec_z(motion->velocity) * 1.5f;
            slow(motion, reaction);
        }
        if ((moby->anim_flags & 2) || (clip && clip->f2 && clip->f2 <= time)) {
            result |= 2;
        }
    }
    rate = rate > 10.0f ? 10.0f : rate;
    rate = rate < 0.0f ? 0.0f : rate;
    math_approach(&moby->anim_speed, rate, 0.24000001f);
    if (outside(moby->position, reaction->min_height)) {
        result |= 3;
    }
    step = motion->velocity;
    if (has(reaction, 2) && (result & 4) && vec_z(step) <= 0.0f) {
        result |= 2;
    }
    if ((result & 2) && (has(reaction, 1) || has(reaction, 2))) {
        result |= 1;
    }
    if (motion->ground_material >= 0 && ((reaction->sinking_material_mask >> motion->ground_material) & 1) && motion->liquid_depth > 0.0f && moby->class_id != 0x268B) {
        result |= 3;
    }
    if (vu0_read_x(length_xy(step)) < 0.022000002f) {
        reaction->still_frames++;
        if (reaction->still_frames >= 50) {
            reaction->still_frames = 50;
            if (reaction->flags & 1) {
                result |= 3;
            } else {
                result |= 2;
            }
        }
    } else {
        reaction->still_frames = 0;
    }
    motion->grounded_frames = 0;
    motion->airborne_frames++;
    return result;
}
