/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Class *class_data;
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2C8 - 0xB0];
    f32 ground_height;
    u8 pad2CC[0x25CC - 0x2CC];
    s32 state;
    u8 pad25D0[0x2CD0 - 0x25D0];
    vu0_q camera;
    u8 pad2CE0[4];
    f32 camera_pitch;
    f32 camera_yaw;
    u8 pad2CEC[0x2ECE - 0x2CEC];
    u8 crouch_throwing;
} Hero;

extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 func_004776D8(Moby *);

static __inline__ f32 distance_xyz(vu0_q b, vu0_q a) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones();
    vu0_q d = vu0_sub_xyz(a, b);
    d = vu0_mul(d, d);
    return vu0_read_x(vu0_sqrt_into(vu0_sum_xyz(d, ones), saved, d));
}

static __inline__ f32 distance_xy(vu0_q b, vu0_q a) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);
    d = vu0_mul(d, d);
    d = vu0_sum_xy(d);
    return vu0_read_x(vu0_sqrt_into(d, saved, d));
}

/* Scores one auto-aim target, lower is better: its distance from the hero plus that distance times
   the yaw off the aim direction, with 80% of the range added for preferred targets. *rejected is
   set when the target is beyond the range, cone or rise. */
f32 auto_aim_score_target(Hero *hero, Moby *moby, f32 aim_yaw, f32 range, f32 cone, f32 rise, s32 *rejected) {
    vu0_q position;
    f32 distance;
    f32 yaw_off;
    f32 angle;
    f32 pitch;
    f32 score;

    *rejected = 0;
    position = hero->position;
    if (hero->state == 20) {
        position = vu0_set_z(position, vu0_load_x(hero->ground_height));
    }
    distance = distance_xyz(moby->position, position);
    if (range < distance) {
        *rejected = 1;
    }
    angle = angle_distance(math_atan2(vec_x(moby->position) - vec_x(position),
                                        vec_y(moby->position) - vec_y(position)), aim_yaw);
    yaw_off = angle;
    pitch = angle_distance(math_atan2(distance_xy(moby->position, position),
                                        vu0_lane_z(moby->position) - vec_z(position)), 0.0f);
    if (hero->state == 1 || hero->state == 29 || hero->crouch_throwing) {
        angle = angle_distance(math_atan2(vec_x(moby->position) - vec_x(hero->camera),
                                            vec_y(moby->position) - vec_y(hero->camera)), hero->camera_yaw);
        pitch = angle_distance(math_atan2(distance_xy(moby->position, hero->camera),
                                            vu0_lane_z(moby->position) - vu0_lane_z(hero->camera)), -hero->camera_pitch);
        yaw_off = angle + pitch;
        angle = fmax_asm(angle, pitch);
    }
    if (0.0f < cone && cone < angle) {
        *rejected = 1;
    }
    if (0.0f < rise && rise < pitch) {
        *rejected = 1;
    }
    score = distance + yaw_off * distance;
    if (func_004776D8(moby) != 0) {
        score += range * 0.8f;
    } else if (moby != 0 && moby->class_data != 0 && moby->class_data->kind == 22) {
        score += range * 0.8f;
    }
    return score;
}
