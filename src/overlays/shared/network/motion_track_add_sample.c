/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef vu0_q vu0_v4;
extern f32 seconds_per_frame;
typedef struct MotionTrack {
    vu0_q samples[2];
    s32 sample_times[2];
    s32 i28;
    u8 pad2C[4];
    vu0_q sample_velocity;
    vu0_q sample_acceleration;
    vu0_q velocity;
    vu0_q acceleration;
    vu0_q q70;
    vu0_q goal;
    vu0_q position;
    u8 padA0[0x50];
    f32 *pF0;
    s32 iF4;
    s32 goal_time;
    s32 time;
    u8 pad100[0x10];
    vu0_q path_samples[2];
    s32 i130[2];
    s32 path_index;
    u8 pad13C[4];
    s32 i140;
    u8 pad144[4];
    s32 flags;
} MotionTrack;
extern f32 points_corner_angle(vu0_q *, vu0_q *, vu0_q *);
extern void motion_track_extrapolate(f32 *out, s32 *outi, s32 base, f32 *a, f32 *b, s32 *p1, s32 *p2, f32 unused, f32 minv);
extern void motion_fit_end_derivatives(vu0_v4 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, s32 *, s32 *, s32 *);
extern void thrown_object_predict_position(vu0_v4 *, s32 *, s32, vu0_v4 *, vu0_v4, vu0_v4 *, s32, s32, f32);
extern void velocity_between_points(void *, void *, void *, s32 *, s32 *);
extern void motion_fit_mid_derivatives(f32 *, f32 *, f32 *, f32 *, f32 *, s32 *, s32 *, s32 *);
static __inline__ s32 other_slot_0061F5A0(s32 i) {
    return (i + 1) % 2;
}

/* Feeds a timed position sample into a motion track that smooths movement: keeps the two latest
   samples in time order, holds back samples on straight runs and works out a goal point,
   velocity and acceleration to move toward it. */
void motion_track_add_sample(MotionTrack *track, vu0_q *sample, s32 time, s32 force) {
    vu0_v4 swap;
    s32 t;
    s32 *older_time;
    s32 *newer_time;
    vu0_q *older;
    vu0_q *newer;
    f32 bend;
    u8 straight;

    t = time;
    older_time = &track->sample_times[track->i28];
    older = &track->samples[track->i28];
    newer = &track->samples[(track->i28 + 1) % 2];
    newer_time = &track->sample_times[(track->i28 + 1) % 2];
    if (time < *older_time) {
        return;
    }
    if (time < *newer_time) {
        t = *newer_time;
        *newer_time = time;
        swap = *(vu0_v4 *)newer;
        *newer = *sample;
        *(vu0_v4 *)sample = swap;
    }
    bend = points_corner_angle(older, newer, sample);
    straight = (track->flags & 4) || bend < track->pF0[0];
    if (force == 0) {
        s32 pending = track->flags & 0x40;
        if (pending || (straight && track->time < *newer_time)) {
            s32 i = track->path_index;
            s32 *pending_times = track->i130;
            s32 n = other_slot_0061F5A0(i);
            if (!pending) {
                s32 *p;
                *(track->path_samples + i) = *sample;
                p = &pending_times[track->path_index];
                *p = time;
                track->flags |= 0x40;
                track->i140 = *newer_time;
            } else {
                s32 *p;
                *(track->path_samples + n) = *sample;
                p = &pending_times[(track->path_index + 1) % 2];
                *p = time;
            }
            return;
        }
    }
    if (force != 0) {
        s32 *pending_times = track->i130;
        s32 *time_a = &pending_times[track->path_index];
        s32 *time_b = &pending_times[(track->path_index + 1) % 2];
        if (*time_a < *time_b) {
            f32 d2 = points_corner_angle(newer, sample, &track->path_samples[(track->path_index + 1) % 2]);
            if (!(track->flags & 4) && track->pF0[0] <= d2) {
                s32 *p;
                *older = *newer;
                bend = d2;
                straight = 0;
                *newer = *sample;
                *sample = *(track->path_samples + (track->path_index + 1) % 2);
                *older_time = *newer_time;
                *newer_time = t;
                p = &pending_times[(track->path_index + 1) % 2];
                t = *p;
                *p = 0;
                track->flags &= ~0x40U;
            } else {
                track->i140 = t;
                track->path_index = (track->path_index + 1) % 2;
            }
        } else {
            track->flags &= ~0x40U;
        }
    }
    track->q70 = track->position;
    track->iF4 = track->time;
    if (straight) {
        f32 f;
        motion_track_extrapolate((f32 *)&track->goal, &track->goal_time, track->time, (f32 *)newer, (f32 *)sample, newer_time, &t, track->pF0[2], track->pF0[3]);
        f = 1.0f / ((f32)(t - *newer_time) / (seconds_per_frame * 1000.0f));
        track->sample_velocity = vu0_sub_xyz(*sample, *newer);
        track->sample_velocity = vu0_scale_f(track->sample_velocity, f);
        qzero_r(&track->sample_acceleration);
    } else {
        motion_fit_end_derivatives((vu0_v4 *)&track->sample_velocity, (vu0_v4 *)&track->sample_acceleration, (vu0_v4 *)older, (vu0_v4 *)newer, (vu0_v4 *)sample, older_time, newer_time, &t);
        swap = *(vu0_v4 *)&track->sample_acceleration;
        thrown_object_predict_position((vu0_v4 *)&track->goal, &track->goal_time, track->time, (vu0_v4 *)&track->sample_velocity, swap, (vu0_v4 *)sample, *newer_time, t, track->pF0[4]);
    }
    if ((track->flags & 2) || track->pF0[1] < bend) {
        track->flags = (track->flags & ~1U) | 0x10;
        velocity_between_points(&track->velocity, &track->position, &track->goal, &track->time, &track->goal_time);
        qzero_r(&track->acceleration);
    } else {
        vu0_q *a;
        vu0_q *b;
        s32 *time_a;
        s32 *time_b;
        if ((track->flags & 1) && track->time < t) {
            track->flags |= 0x20;
        }
        if (track->time > t) {
            a = newer;
            b = &track->position;
            time_a = newer_time;
            time_b = &track->time;
        } else if (*older_time < track->time) {
            a = older;
            b = &track->position;
            time_a = older_time;
            time_b = &track->time;
        } else {
            a = &track->position;
            b = older;
            time_a = &track->time;
            time_b = older_time;
        }
        track->flags &= ~1U;
        track->flags &= ~0x10U;
        motion_fit_mid_derivatives((f32 *)&track->velocity, (f32 *)&track->acceleration, (f32 *)a, (f32 *)b, (f32 *)&track->goal, time_a, time_b, &track->goal_time);
        if (track->time <= *older_time) {
            f32 f = (f32)(*older_time - track->time) / (seconds_per_frame * 1000.0f);
            track->velocity = vu0_sub_xyz(track->velocity, vu0_scale_xyz(track->acceleration, vu0_float_x(f)));
        }
    }
    *older = *sample;
    *older_time = time;
    track->i28 = (track->i28 + 1) % 2;
}
