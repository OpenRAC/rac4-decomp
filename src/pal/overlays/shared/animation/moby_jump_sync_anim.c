/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x5];
    u8 f5;
} Header;

typedef struct {
    u8 pad00[0x4];
    Header *f4;
} Motion;

typedef struct {
    u8 pad00[0x18];
    Motion *f18;
} Animation;

typedef struct {
    u8 pad00[0x48];
    Animation *sequences[1];
} Class;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x4];
    Class *class_data;
    u8 pad28[0x20];
    f32 anim_speed;
    u8 pad4C[0x8];
    u8 anim_id;
    u8 pad55[0xA3];
    f32 yaw;
} Moby;

typedef struct {
    u8 pad00[0x24];
    f32 gravity;
    u8 pad28[0xB];
    u8 f33;
    u8 pad34[0x28];
    Moby *f5C;
    u8 pad60[0x5C];
    f32 fBC;
    u8 padC0[0x40];
    f32 ground_height;
    f32 anim_rate;
    u8 pad108[0x18];
    vu0_q velocity;
    u8 pad130[0x20];
    vu0_q saved_velocity;
} JumpMotion;

extern f32 moby_compute_anim_time(Moby *);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern JumpMotion *moby_get_motion_vars_pal(Moby *);
extern s32 moby_mover_hold_position(Moby *);
extern void moby_motion_move(Moby *, vu0_q, f32);

static __inline__ Header *header_of(Moby *moby) {
    return moby->class_data->sequences[moby->anim_id]->f18->f4;
}

static __inline__ void set_rate(JumpMotion *walker, f32 rate) {
    walker->anim_rate = rate;
    if (walker->f5C != 0) {
        walker->f5C->anim_speed = rate;
    }
}

static __inline__ f32 clamp(f32 value, f32 high, f32 low) {
    value = value > high ? high : value;
    return value < low ? low : value;
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ s32 is_above(f32 depth, f32 rise) {
    return -depth < rise;
}

/* Runs a walker's jump against its animation: between the two outer frames it moves and falls, and sets the
   animation's rate so that the middle frame meets the highest point and the last one the landing. */
s32 moby_jump_sync_anim(Moby *moby, f32 start_frame, f32 apex_frame, f32 land_frame) {
    JumpMotion *motion = moby_get_motion_vars_pal(moby);
    f32 frame;
    f32 part;

    if (motion != 0) {
        Moby *legs = moby;
        Header *header = header_of(moby);

        if (header->f5 != motion->f33) {
            if (motion->f5C != 0) {
                header = header_of(motion->f5C);
                legs = motion->f5C;
            }
        }
        if (legs == 0) {
            return 0;
        }
        if (header->f5 == motion->f33) {
            goto run;
        }
    }
    return 0;
run:
    frame = moby_compute_anim_time(moby);
    part = (frame - start_frame) / (land_frame - start_frame);
    if (part >= 0.0f && part <= 1.0f) {
        f32 scale = 0.00040000002f;
        f32 rise;
        vu0_q step;

        motion->velocity = motion->saved_velocity;
        step = vu0_float_x(motion->gravity * scale);
        motion->velocity = vu0_sub_z(motion->velocity, step);
        moby_motion_move(moby, motion->velocity, moby->yaw);
        rise = ((f32 *)&motion->velocity)[2];
        if (rise > 0.0f) {
            f32 left = (apex_frame - frame) * 2.0f;
            f32 time = rise / (motion->gravity * scale);

            set_rate(motion, ratio(left, time));

        } else {
            f32 depth;

            if (motion->ground_height <= 0.0f) {
                motion->ground_height = collision_ground_height(moby->position, 0, 0, 0.5f, 32.0f);
            }
            depth = vec_z(moby->position) - motion->ground_height;
            if ((u8)is_above(depth, rise)) {
                f32 roots[2];
                f32 time;
                f32 fall = motion->gravity * scale * -0.5f;

                quadratic_solve(roots, roots + 1, fall, rise - fall, depth);
                time = 500.0f;
                if (roots[0] > 0.0f && roots[0] < 60.0f) {
                    time = roots[0];
                }
                set_rate(motion, ratio((land_frame - frame) * 2.0f, time));
            } else {
                step = vu0_float_x(motion->ground_height);
                moby->position = vu0_set_z(moby->position, step);
                set_rate(motion, 1.0f);
                motion->fBC = 0.0f;
                motion->velocity = vu0_zero_q();
            }
            motion->anim_rate = clamp(motion->anim_rate, 5.0f, 0.0f);
            if (motion->f5C != 0) {
                motion->f5C->anim_speed = clamp(motion->f5C->anim_speed, 5.0f, 0.0f);
            }
        }
        motion->saved_velocity = motion->velocity;
    } else {
        moby_mover_hold_position(moby);
        set_rate(motion, 1.0f);
    }
    moby->anim_speed = clamp(moby->anim_speed, 10.0f, 0.0f);
    if (motion->f5C != 0) {
        motion->f5C->anim_speed = clamp(motion->f5C->anim_speed, 10.0f, 0.0f);
    }
    return 1;
}
