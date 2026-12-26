/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    vu0_q f0[2];
    s32 f20[2];
    s32 f28;
    u8 pad2C[4];
    vu0_q f30;
    vu0_q f40;
    vu0_q f50;
    vu0_q f60;
    vu0_q f70;
    vu0_q target_position;
    vu0_q position;
    vu0_q velocity;
    vu0_q fB0;
    u8 padC0[0x28];
    s32 fE8;
    f32 fEC;
    f32 *fF0;
    s32 fF4;
    s32 fF8;
    s32 fFC;
    u8 pad100[0x10];
    vu0_q f110[2];
    s32 f130[2];
    s32 f138;
    u8 pad13C[4];
    s32 f140;
    s32 f144;
    u32 f148;
    u8 pad14C[0xC];
    s32 f158;
    s32 f15C;
    vu0_q f160;
    vu0_q f170;
    vu0_q f180;
} MotionSmoothingTrack;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
} State;

extern State D_L00_001721E0;
extern f32 seconds_per_frame_l00;

extern void motion_track_add_sample(MotionSmoothingTrack *, vu0_q *, s32, s32);
extern void math_velocity_approach_accel(f32, f32 *, f32, f32, f32);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    v = vu0_mul(v, v);
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(v, vu0_ones()), saved));
}

/* The length of a vector on the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Whether a track moves further in a step than the way that is left. */
static __inline__ s32 is_faster(MotionSmoothingTrack *track) {
    s32 faster = track->fEC < length_of(track->velocity);

    return (u8)faster;
}

/* A hundredth of a step: closer than this counts as there. */
static __inline__ f32 hundredth(f32 step) {
    return step * 0.01f;
}

/* The way covered in a time from a speed and an acceleration. */
static __inline__ vu0_q travel(vu0_q speed, vu0_q accel, f32 time) {
    speed = vu0_scale_xyz(speed, vu0_float_x(time));
    accel = vu0_scale_xyz(accel, vu0_float_x(time * (0.5f * time)));
    return vu0_add_xyz(speed, accel);
}

/*
 * Advances a position smoothing track by one frame: takes a newly received
 * position when there is one, then moves the output towards where the track
 * says it should be, with limited speed and acceleration.
 */
void motion_track_update(MotionSmoothingTrack *track, vu0_q *sample, s32 *time) {
    f32 accel = track->fF0[8];
    f32 decel = track->fF0[9];
    s32 elapsed;
    f32 distance;
    vu0_q old_position;
    vu0_q old_velocity;

    if (track->f15C >= 0 && D_L00_001721E0.f218 >= track->f15C) {
        track->f180 = track->f170;
        track->f170 = track->f160;
        track->f15C = -1;
    }
    if (sample != 0) {
        if ((*time >> 9) != (track->f158 >> 9) && track->f158 != -1 && (*time & 0x1FF) < 0x100) {
            track->f160 = *sample;
            track->f15C = *time + 0xF5;
        }
        track->f158 = *time;
        track->fE8 = 0;
        track->f148 &= ~0x80;
        motion_track_add_sample(track, sample, *time, 0);
    }
    elapsed = D_L00_001721E0.f218 - track->f144;
    if ((track->f148 & 0x40) && elapsed >= track->f140) {
        track->fE8 = 0;
        track->f148 &= ~0x80;
        motion_track_add_sample(track, &track->f110[track->f138], track->f130[track->f138], 1);
    }
    old_position = track->position;
    old_velocity = track->velocity;
    distance = length_of(vu0_sub_xyz(track->target_position, old_position));
    if (elapsed < track->fF8) {
        track->fEC = distance;
    } else if (((u8)track->f148 ^ 1) & 1) {
        if (distance < 0.2f || (0.0f < track->fEC && track->fEC < distance && is_faster(track))) {
            track->fEC = 0.0f;
            track->f148 |= 1;
        } else {
            track->fEC = distance;
        }
    } else {
        track->fEC = distance;
    }
    if (track->fE8 != 0 && elapsed >= track->fE8) {
        track->fE8 = 0;
        track->f148 |= 0x80;
    }
    if (track->f148 & 0x80) {
        f32 speed = length_xy(track->velocity);
        vu0_q step;

        speed = track->fF0[6] * 0.020000001f < speed ? track->fF0[6] * 0.020000001f : speed;
        math_velocity_approach_accel(0.0f, &speed, 0.0f, track->fF0[9] * 1.44f, track->fF0[6] * 0.020000001f);
        speed = 0.0f > speed ? 0.0f : speed;
        step = vu0_resize_xy(&track->velocity, speed);
        track->velocity = step;
        track->position = vu0_add_xyz(track->position, step);
    } else if (track->f148 & 1) {
        f32 limit = track->fF0[6];
        f32 seconds = (elapsed - track->f20[(track->f28 + 1) % 2]) / (seconds_per_frame_l00 * 1000.0f);
        f32 speed;
        f32 height;
        f32 rest;
        vu0_q goal;
        Vector target;
        vu0_q error;
        vu0_q none = vu0_const_x(0);

        goal = vu0_add_xyz(*(track->f0 + (track->f28 + 1) % 2), travel(track->f30, track->f40, seconds));
        track->position = vu0_set_z(track->position, none);
        height = vec_z(goal);
        target.q = goal;
        target.q = vu0_set_z(target.q, none);
        speed = length_xy(track->velocity);
        speed = limit * 0.020000001f < speed ? limit * 0.020000001f : speed;
        error = vu0_sub_xyz(target.q, track->position);
        rest = length_of(error);
        math_velocity_approach_accel(rest, &speed, accel * 1.44f, decel * 1.44f, limit * 0.020000001f);
        error = vu0_resize_at(&error, speed);
        track->position = vu0_add_xyz(track->position, error);
        if (fabs_asm(rest - speed) < hundredth(limit * 0.020000001f)) {
            track->position = target.q;
        }
        track->position = vu0_set_z(track->position, vu0_float_x(height));
    } else {
        f32 limit = track->fF0[7];
        f32 seconds = elapsed - track->fF4;
        f32 speed;
        f32 height;
        f32 rest;
        vu0_q goal;
        Vector target;
        vu0_q error;
        vu0_q none = vu0_const_x(0);

        seconds = seconds / (seconds_per_frame_l00 * 1000.0f);
        goal = vu0_add_xyz(track->f70, travel(track->f50, track->f60, seconds));
        track->position = vu0_set_z(track->position, none);
        height = vec_z(goal);
        target.q = goal;
        target.q = vu0_set_z(target.q, none);
        speed = length_xy(track->velocity);
        speed = limit * 0.020000001f < speed ? limit * 0.020000001f : speed;
        error = vu0_sub_xyz(target.q, track->position);
        rest = length_of(error);
        math_velocity_approach_accel(rest, &speed, accel * 1.44f, decel * 1.44f, limit * 0.020000001f);
        error = vu0_resize_at(&error, speed);
        track->position = vu0_add_xyz(track->position, error);
        if (fabs_asm(rest - speed) < hundredth(limit * 0.020000001f)) {
            track->position = target.q;
        }
        track->position = vu0_set_z(track->position, vu0_float_x(height));
    }
    if (elapsed != track->fFC) {
        f32 rate = 1.0f / ((elapsed - track->fFC) / (seconds_per_frame_l00 * 1000.0f));

        track->velocity = vu0_sub_xyz(old_position, track->position);
        track->fFC = elapsed;
        track->velocity = vu0_scale_xyz(track->velocity, vu0_float_x(rate));
        track->fB0 = vu0_sub_xyz(old_velocity, track->velocity);
        track->fB0 = vu0_scale_xyz(track->fB0, vu0_float_x(rate));
    }
}
