/* cflags: -mvu0-use-vf0-vf5 @divpad -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    f32 x;
    f32 x_velocity;
    f32 y;
    f32 y_velocity;
    s32 f10;
    f32 turn_rate;
    s32 f18;
    f32 f1C;
    f32 f20;
} CameraLookStick;

typedef struct {
    vu0_q offset;
    u8 pad10[0x24];
    f32 yaw_turn;
    f32 pitch_turn;
} CameraArm;

typedef struct {
    u8 pad00[0x22];
    s16 f22;
    u8 pad24[0x15C];
    CameraArm arm;
    u8 pad1C0[0x20];
    CameraLookStick look_stick;
    u8 pad204[0x44];
    s16 f248;
} CameraFollowData;

typedef struct {
    u8 pad00[0x70];
    CameraFollowData *follow_data;
    u8 pad74[0x20];
    s32 player_index;
} Camera;

typedef struct {
    u8 pad00[0x20];
    vu0_q up;
    u8 pad30[0x440];
} PlayerCameraBasis;

extern PlayerCameraBasis player_camera_views[];
typedef struct {
    s32 f0;
} Mode;

extern Mode is_multiplayer;
extern s32 *hero_count_ptr;
extern s32 D_0021DDA0;
f32 camera_arm_look_step_limits[3];

extern f32 camera_spring_value(f32, f32 *, f32, f32, f32, f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ void unit_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
    vu0_normalize(out);
}

/* A vector scaled to length 1, by value. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    unit_to(&r, &v);
    return r;
}

/* The quaternion of a turn about an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A vector turned by a quaternion. */
static __inline__ void spin_to(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    *out = vu0_spin_back(*v, vu0_scale(*quat, vu0_root2_x()));
}

/* A vector turned about an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q axis, f32 angle, vu0_q in) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    spin_to(out, &in, &quat);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static __inline__ vu0_q cross_unit(vu0_q a, vu0_q b) {
    vu0_q r = vu0_cross_xyz(b, a, b);

    vu0_normalize(&r);
    return r;
}

/* FAKEMATCH: the disc saves $s3, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void camera_arm_apply_look(Camera *camera, f32 x, f32 y) __attribute__((register_precision(s3, 128)));

/* Turns the camera arm by the look input: x, smoothed, about the body's up axis, y, outside a dead zone of 0.3, up or
 * down within a limit per frame. */
void camera_arm_apply_look(Camera *camera, f32 x, f32 y) {
    PlayerCameraBasis *body = &player_camera_views[camera->player_index];
    CameraFollowData *follow = camera->follow_data;
    CameraLookStick *look = &follow->look_stick;
    CameraArm *arm = &follow->arm;
    f32 rate = look->turn_rate;
    f32 drag, tilt, angle;
    vu0_q side;

    follow->look_stick.x = camera_spring_value(follow->look_stick.x, &follow->look_stick.x_velocity, x, 2.0f, 4.0f, 0.0f);
    if (is_multiplayer.f0 == 1 && *hero_count_ptr >= 2 && D_0021DDA0 == 1) {
        rate = rate * 60.0f / 30.0f;
    }
    arm->yaw_turn = rate * look->x;
    if (y < -0.3f) {
        y = (y + 0.3f) * 1.4285715f;
    } else if (y > 0.3f) {
        y = (y - 0.3f) * 1.4285715f;
    } else {
        y = 0.0f;
    }
    if (y == 0.0f || (__builtin_fabsf(y) < __builtin_fabsf(look->y) && ((y > 0.0f && look->y > 0.0f) || (y < 0.0f && look->y < 0.0f)))) {
        drag = 0.01f;
    } else {
        drag = 0.02f;
    }
    look->y = camera_spring_value(look->y, &look->y_velocity, y, 2.0f, 4.0f, drag);
    tilt = look->y * 0.6981317f;
    if (x == 0.0f) {
        turn_about(&arm->offset, body->up, look->f20, arm->offset);
    } else {
        turn_about(&arm->offset, body->up, arm->yaw_turn, arm->offset);
    }
    angle = dot(arm->offset, body->up);
    y = length(arm->offset);
    side = cross_unit(arm->offset, body->up);
    y = math_atan2(y, angle);
    if (__builtin_fabsf(y) < __builtin_fabsf(tilt)) {
        if (drag == 0.01f) {
            look->y = y / 0.6981317f;
        }
    }
    if (y < tilt) {
        if (tilt < angle_add(y, camera_arm_look_step_limits[D_0021DDA0])) {
            arm->pitch_turn = angle_sub(tilt, y);
        } else {
            arm->pitch_turn = camera_arm_look_step_limits[D_0021DDA0];
        }
    } else if (tilt < y) {
        if (camera->follow_data->f248 >= 0) {
            if (angle_add(y, -camera_arm_look_step_limits[D_0021DDA0]) < tilt) {
                arm->pitch_turn = angle_sub(tilt, y);
            } else {
                arm->pitch_turn = -camera_arm_look_step_limits[D_0021DDA0];
            }
        } else {
            arm->pitch_turn = 0.0f;
        }
    } else {
        arm->pitch_turn = 0.0f;
    }
    if (tilt < 0.0f) {
        camera->follow_data->f22 = 1;
    }
    turn_about(&arm->offset, side, arm->pitch_turn, arm->offset);
}
