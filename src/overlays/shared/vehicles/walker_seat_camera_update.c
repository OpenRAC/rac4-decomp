/* cflags: -mvu0-use-vf0-vf5 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x4C];
    s32 (*get_view_index)(void *);
} Vt;

typedef struct {
    vu0_q position;
    vu0_q angles;
} View;

typedef struct {
    u8 pad00[0x14];
    Vt *vt;
    u8 pad18[0x266D - 0x18];
    u8 is_local;
    u8 pad266E[0x2EFC - 0x266E];
    View *view;
} Player;

typedef struct {
    u8 pad000[0x2B8];
    Player *driver;
    Player *gunner;
} Ride;

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x2B0];
    u8 foot_planted[4];
    u8 pad2B4[0x2C];
    Ride *ride;
    f32 camera_yaw;
    f32 driver_camera_height;
    u8 pad2EC[8];
    Moby *legs;
    u8 pad2F8[0x3C];
    f32 gunner_camera_height;
    u8 pad338[0x58];
    vu0_q driver_camera_offset;
    vu0_q driver_camera_angles;
    vu0_q gunner_camera_offset;
    vu0_q gunner_camera_angles;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
    vu0_q fF0;
};

extern s32 D_002239D0;
extern vu0_q *walker_driver_camera_backs;
extern vu0_q walker_gunner_camera_back_vectors[];
vu0_q *walker_gunner_camera_backs = walker_gunner_camera_back_vectors;
f32 walker_gunner_camera_follow_scale = 1.5f;

extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 collision_sweep_sphere(f32, vu0_q, vu0_q, s32, void *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern vu0_q vector_turn_toward(void *, vu0_q, vu0_q, s32, f32, f32, s32);
extern void ridden_vehicle_set_collision(void *, s64);
extern void camera_scripted_set_position(s32, vu0_q);
extern void camera_scripted_set_angles(s32, vu0_q *);
extern vu0_q vector_turn_around_axis(void *, vu0_q, vu0_q, vu0_q, f32, f32, s32, s32);

/* Length of a vector on the ground. */
static inline f32 lengthXY(const vu0_q *v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(*v)), saved));
}

/* Turns an angle back to the last one by a part of the way. */
static inline void approach(f32 *angle, const f32 *last, f32 scale) {
    f32 step = angle_sub(*angle, *last) * 0.08f;

    *angle = angle_add(*last, step * scale);
}

/* The z axis, from the constant (0, 0, 0, 1). */
static inline vu0_q upAxis(void) {
    vu0_q axis[1];

    axis[0] = vu0_rotated_axis();
    return axis[0];
}

/* A vector in memory turned by a matrix. */
static inline vu0_q turnAt(const vu0_q *v, const vu0_q *m) {
    return vu0_turn(*v, m);
}

/* A vector in memory, its z raised. */
static inline vu0_q lifted(const vu0_q *v, f32 z) {
    return vu0_add_z(*v, vu0_float_x(z));
}

/* Adds a vector to one in memory and stores the sum. */
static inline void add_into(const vu0_q *v, vu0_q by, vu0_q *out) {
    *out = vu0_add_xyz(*v, by);
}

/* Moves the camera of one seat of the vehicle to its place behind it, clear of the walls. */
void walker_seat_camera_update(Moby *moby, Vars *vars, vu0_q offset, vu0_q back, vu0_q *angles, s32 front) {
    vu0_q turned[1];
    vu0_q target;
    f32 height_lift = 0.0f;
    f32 scale;
    f32 *last_height;
    vu0_q *camera_offset;
    vu0_q *last_angles;
    vu0_q from;
    vu0_q position;
    vu0_q eye;
    f32 hit_fraction;
    Player *player;
    f32 *new_angles = (f32 *)turned;

    turned[0] = *angles;
    if (front) {
        last_height = &vars->driver_camera_height;
        camera_offset = &vars->driver_camera_offset;
        last_angles = &vars->driver_camera_angles;
        scale = 1.0f;
    } else {
        last_height = &vars->gunner_camera_height;
        camera_offset = &vars->gunner_camera_offset;
        last_angles = &vars->gunner_camera_angles;
        scale = walker_gunner_camera_follow_scale;
    }
    approach(&new_angles[1], &((f32 *)last_angles)[1], scale);
    approach(&new_angles[2], &((f32 *)last_angles)[2], scale);
    *last_angles = *(vu0_q *)new_angles;
    if (moby->state == 3) {
        if (lengthXY(camera_offset) < 0.01f) {
            Player *rider = front ? vars->ride->driver : vars->ride->gunner;

            *camera_offset = vu0_sub_xyz(rider->view->position, moby->position);
            *last_angles = rider->view->angles;
            if (lengthXY(camera_offset) < 0.01f) {
                if (front) {
                    *camera_offset = turnAt(&walker_driver_camera_backs[1], moby->basis);
                } else {
                    *camera_offset = turnAt(&walker_gunner_camera_backs[1], moby->basis);
                }
                *last_angles = moby->fF0;
            }
        }
        target = vector_turn_around_axis(&D_002239D0, *camera_offset, back, upAxis(), scale * 0.055f, 0.0f, 0, 1);
    } else {
        if (vars->legs != 0 && vars->legs->state != 3) {
            Vars *other = vars->legs->vars;
            s32 i;

            for (i = 0; i < 4; i++) {
                if (other->foot_planted[i] != 0) {
                    height_lift = vu0_lane_z(moby->position) - *last_height;
                    break;
                }
            }
        } else {
            height_lift = 0.0f;
        }
        target = vector_turn_toward(&D_002239D0, *camera_offset, lifted(&back, height_lift), 0, scale * 0.055f, 0.0f, 1);
        target = vu0_sub_z(target, vu0_float_x(height_lift * 0.65f));
        {
            f32 z = vu0_lane_z(*camera_offset);

            height_lift = vu0_lane_z(target) - z;
            if (fabs_asm(height_lift) > 0.1f) {
                height_lift = height_lift < 0.1f ? height_lift : 0.1f;
                height_lift = height_lift > -0.1f ? height_lift : -0.1f;
                target = vu0_set_z(target, vu0_float_x(z + height_lift));
            }
        }
    }
    *camera_offset = target;
    position = moby->position;
    *last_height = vec_z(position);
    target = vu0_add_xyz(target, position);
    ridden_vehicle_set_collision(moby, 0);
    {
        vu0_q high = vu0_join(vu0_xy_zero(), vu0_z_const(0x40133333));
        vu0_q low = vu0_join(vu0_xy_zero(), vu0_z_const(0x3F4CCCCD));

        add_into(&offset, low, &from);
        add_into(&moby->position, high, &eye);
    }
    hit_fraction = collision_sweep_sphere(0.41f, eye, from, 0x20004, moby);
    if (hit_fraction < 1.0f) {
        from = vector_lerp(eye, from, hit_fraction);
    }
    hit_fraction = collision_sweep_sphere(0.4f, from, target, 0x20004, moby);
    if (hit_fraction < 1.0f) {
        target = vector_lerp(from, target, hit_fraction);
        *camera_offset = vu0_sub_xyz(target, moby->position);
    }
    ridden_vehicle_set_collision(moby, 1);
    player = front ? vars->ride->driver : vars->ride->gunner;
    if (player != 0 && player->is_local != 0) {
        camera_scripted_set_position(player->vt->get_view_index(player), target);
        camera_scripted_set_angles(player->vt->get_view_index(player), (vu0_q *)new_angles);
    }
    if (front) {
        vars->camera_yaw = new_angles[2];
    }
}
