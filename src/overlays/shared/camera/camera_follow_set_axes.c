/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s16 time;
    u8 pad2[2];
    f32 eye;
    f32 orbit;
    f32 eye_speed;
    f32 orbit_speed;
    f32 tilt;
    f32 tilt_speed;
    f32 tilt_rate;
    f32 tilt_drag;
    f32 blend;
    f32 angle;
} Look;

typedef struct {
    u8 pad0[0x40];
    vu0_q target;
    u8 pad50[0xD0 - 0x50];
    f32 height;
    u8 padD4[0xE4 - 0xD4];
    u8 mode;
} Point;

typedef struct {
    vu0_q offset;
    vu0_q rest;
    u8 pad20[0x30 - 0x20];
    f32 height;
} Arm;

typedef struct {
    u8 pad0[0x20];
    Look look;
    u8 pad4C[0x60 - 0x4C];
    Point point;
    u8 pad150[0x180 - 0x150];
    Arm arm;
} Follow;

typedef struct {
    vu0_q basis[3];
    vu0_q pos;
    vu0_q from;
    u8 pad50[0x70 - 0x50];
    Follow *follow;
    u8 pad74[0x94 - 0x74];
    s32 player;
} Camera;

typedef struct {
    u8 pad0[0x20];
    vu0_q up;
    u8 pad30[0x150 - 0x30];
    vu0_q target;
    u8 pad160[0x470 - 0x160];
} View;

typedef struct {
    u8 pad0[0x26C];
    s32 f26C;
    u8 pad270[0x470 - 0x270];
} Player;

typedef struct {
    vu0_q q;
} Vector;

extern View player_camera_views[];
extern Player mp_players[];

extern s32 timer_tick_short(s16 *);
extern f32 camera_spring_value(f32 *, f32, f32, f32, f32, f32);
extern f32 camera_spring_angle(f32 *, f32, f32, f32, f32, f32);
extern f32 fast_asin(f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_sub(f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The same, with the place of the result known before the copy. */
static __inline__ vu0_q unit_first(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_first(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);
    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;
    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

/* The dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());
    vu0_q root;

    root = vu0_sqrt_slot_x(sum, saved);
    saved[1] = root;
    return vu0_read_x(root);
}

/* v times k. */
static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

/* v without its part along the unit vector up. */
static __inline__ vu0_q flat(vu0_q v, vu0_q up) {
    return vu0_sub_xyz(v, scaled(up, dot(v, up)));
}

/* The cross product a x b. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* a over b. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* a and b added. */
static __inline__ f32 plus(f32 a, f32 b) {
    return a + b;
}

/* Sets the axes of a following camera for the frame: along its target, or from the target to the eye with the eased
 * heights and tilt, at most 70 degrees up or down; at the start it blends over from the earlier direction. */
void camera_follow_set_axes(Camera *camera) {
    View *view = &player_camera_views[camera->player];
    Follow *follow = camera->follow;
    Point *point = &follow->point;
    Look *look = &follow->look;

    if (point->mode == 0xB) {
        camera->basis[0] = unit_of(vu0_sub_xyz(player_camera_views[camera->player].target, camera->pos));
        timer_tick_short(&look->time);
    } else {
        Arm *arm = &follow->arm;
        Vector offset;
        vu0_q eye, part, foot;
        f32 distance, drop, height;

        part = scaled(view->up, dot(point->target, view->up));
        eye = vu0_sub_xyz(point->target, part);
        part = scaled(view->up, dot(camera->pos, view->up));
        foot = vu0_sub_xyz(camera->pos, part);
        offset.q = vu0_sub_xyz(eye, foot);
        if (look->angle != 0.0f) {
            turn_about(&offset.q, offset.q, view->up, look->angle);
        }
        distance = length(offset.q);
        if (0.05f <= distance) {
            camera->basis[0] = scaled(offset.q, 1.0f / distance);
        } else {
            camera->basis[0] = flat(camera->basis[0], view->up);
        }
        camera->basis[1] = unit_of(cross(view->up, camera->basis[0]));
        look->orbit = camera_spring_value(&look->orbit_speed, look->orbit, arm->height, 0.004f, 0.2f, 0.0f);
        height = camera_spring_value(&look->eye_speed, look->eye, point->height, 0.004f, 0.2f, 0.0f);
        drop = look->orbit - height;
        look->eye = height;
        height = -dot(arm->rest, view->up);
        part = scaled(view->up, height);
        part = vu0_sub_xyz(part, offset.q);
        eye = vu0_sub_xyz(camera->pos, part);
        part = scaled(view->up, -drop);
        eye = vu0_sub_xyz(eye, part);
        offset.q = vu0_sub_xyz(eye, camera->pos);
        distance = length(offset.q);
        if (distance != 0.0f) {
            f32 pitch, rise, reach;
            f32 slope;

            pitch = 1.5707964f - fast_asin(dot(camera->basis[0], offset.q) / distance);
            camera->basis[2] = cross(camera->basis[0], camera->basis[1]);
            if (dot(camera->basis[2], offset.q) < 0.0f) {
                pitch = -pitch;
            }
            rise = dot(arm->offset, view->up);
            reach = length(arm->offset);
            slope = 0.0f;
            if ((mp_players + camera->player)->f26C != 0) {
                f32 part = ratio(math_atan2(reach, rise), 0.6981317f);

                if (part < -0.1f) {
                    part = -part;
                    if (0.5f < part) {
                        part = 1.0f - part;
                        part += part;
                    } else {
                        part += part;
                    }
                    slope = plus(part * 0.2617994f, slope);
                }
            }
            look->tilt = camera_spring_angle(&look->tilt_speed, look->tilt, slope, look->tilt_rate, look->tilt_drag, 0.0f);
            pitch = angle_sub(pitch, look->tilt);
            pitch = pitch > 1.2217305f ? 1.2217305f : pitch;
            pitch = pitch < -1.2217305f ? -1.2217305f : pitch;
            turn_about(&camera->basis[0], camera->basis[0], camera->basis[1], pitch);
            vu0_normalize(&camera->basis[0]);
        }
    }
    if (look->time != 0) {
        timer_tick_short(&look->time);
        camera->basis[0] = vu0_lerp_xyz(camera->basis[0], camera->from, vu0_float_x((f32)look->time * look->blend));
        vu0_normalize(&camera->basis[0]);
    }
    camera->basis[1] = unit_of(cross(view->up, camera->basis[0]));
    camera->basis[2] = cross(camera->basis[0], camera->basis[1]);
}
