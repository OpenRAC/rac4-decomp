/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Target;

typedef struct {
    u8 pad0[0x60];
    vu0_q m[4];
    vu0_q position;
    u8 padB0[0x280 - 0xB0];
    vu0_q ground_position;
    u8 pad290[0x2C8 - 0x290];
    f32 ground_height;
    u8 pad2CC[0x25CC - 0x2CC];
    s32 state;
    u8 pad25D0[0x2CD0 - 0x25D0];
    vu0_q camera;
    u8 pad2CE0[0x2ECE - 0x2CE0];
    u8 crouch_throwing;
} Hero;

extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 moby_is_crate(Target *);

/* A point turned and moved by a matrix; the caller's ACC variable lets two of them overlap. */
static __inline__ vu0_q transformed(vu0_q v, const vu0_q *m, s32 *acc) {
    vu0_q out[1];

    out[0] = vu0_turn4_acc(v, m, acc);
    return out[0];
}

/* A point turned and moved by a matrix. */
static __inline__ vu0_q seen_from(vu0_q v, const vu0_q *m) {
    vu0_q out[1];

    out[0] = vu0_turn4(v, m);
    return out[0];
}

/* Length of a vector on the ground. */
static __inline__ f32 length_xy(vu0_q a) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(a, a)), saved));
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q b, vu0_q a) {
    vu0_q saved[2];
    s32 acc;

    a = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(a, a), vu0_ones(), acc), saved));
}

/* The score of one target seen in first person: its distance plus the distance times its yaw off the aim direction,
 * measured in the hero's frame (in the camera's in states 1 and 29). *out is set when it is beyond the range, the cone
 * or the rise. */
f32 auto_aim_score_target_first_person(Hero *hero, Target *target, vu0_q *forward, s32 *out, vu0_q *view, f32 range, f32 cone, f32 rise) {
    vu0_q position, direction, facing, seen;
    s32 acc;
    f32 range_to, yaw, limit, pitch, angle, facing_angle, result;

    *out = 0;
    position = hero->position;
    if (hero->state == 20 && hero->ground_height > 0.0f) {
        position = hero->ground_position;
    }
    range_to = distance(target->position, position);
    if (range < range_to) {
        *out = 1;
    }
    direction = vu0_sub_xyz(target->position, position);
    direction = transformed(direction, hero->m, &acc);
    facing = transformed(*forward, hero->m, &acc);
    angle = math_atan2(vec_x(direction), vec_y(direction));
    facing_angle = math_atan2(vec_x(facing), vec_y(facing));
    yaw = angle_distance(angle, facing_angle);
    limit = yaw;
    pitch = math_atan2(length_xy(direction), vec_z(direction));
    if (hero->state == 1 || hero->state == 29 || hero->crouch_throwing) {
        seen = vu0_sub_xyz(target->position, hero->camera);
        seen = seen_from(seen, view);
        angle = math_atan2(vec_x(seen), vec_y(seen));
        pitch = math_atan2(length_xy(seen), vec_z(seen));
        yaw = angle + pitch;
        limit = fmax_asm(angle, pitch);
    }
    if (0.0f < cone && cone < limit) {
        *out = 1;
    }
    if (0.0f < rise && rise < pitch) {
        *out = 1;
    }
    result = range_to + yaw * range_to;
    if (moby_is_crate(target)) {
        result += range * 0.8f;
    }
    return result;
}
