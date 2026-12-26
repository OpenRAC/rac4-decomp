/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 x, y, z, w;
} Floats;

typedef struct {
    u8 pad0[0x40];
    union {
        vu0_q q;
        Floats f;
    } position;
    u8 pad50[8];
    f32 f58;
    u8 pad5C[0x24];
    vu0_q f80;
    u8 pad90[0x6C];
    s32 fFC;
    s32 f100;
} Hero;

typedef struct {
    f32 smoothed_x;
    f32 smoothed_y;
    f32 smoothed_height;
    f32 fC;
    f32 f10[4];
    vu0_q down;
    vu0_q f30;
    vu0_q f40;
    vu0_q f50;
    vu0_q last_hero_position;
    vu0_q movement;
    vu0_q across_direction;
    vu0_q along_movement;
    f32 movement_distance;
    f32 across_distance;
    f32 along_distance;
    f32 value_history[5];
    u8 padC0[0x30];
} CameraTracking;

typedef struct {
    u8 pad0[0x86];
    s16 f86;
} Mode;

typedef struct {
    u8 pad0[0x50];
    Mode *mode;
    u8 pad54[0xC];
    CameraTracking track;
    Hero hero;
    u8 pad260[0x210];
} Camera;

extern Camera cameras[];
f32 camera_tracking_damping = 0.2f;
f32 camera_tracking_stiffness = 0.015f;
f32 camera_tracking_slow_spring_rate = 0.011f;
extern vu0_q camera_spring_vector(vu0_q, vu0_q, vu0_q *, f32, f32, f32);
extern f32 camera_spring_value(f32 *, f32, f32, f32, f32, f32);

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q root = vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved);

    return vu0_read_x(root);
}

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

static __inline__ vu0_q length_quad(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
     
    vu0_q ones = vu0_ones();
    vu0_q sum = vu0_sum_acc(vu0_mul(v, v), ones, acc);

    return vu0_sqrt_in_slot(sum, saved);
}

/* Every coordinate moved by the same amount. */
static __inline__ vu0_q nudge(vu0_q v, vu0_q by) {
    __asm__("vaddx.xyz %0, %0, %1x" : "+j"(v) : "j"(by));
    return v;
}

/* Updates a player's camera tracking: a smoothed down direction, the hero's movement split into parts along and across it, a smoothed height and a short history of one hero value. */
void camera_update_tracking(s32 player, s32 reset) {
    Camera *camera = &cameras[player];
    Hero *hero = &camera->hero;
    CameraTracking *track = &camera->track;
    vu0_q down = vu0_resize_copy(hero->f80, -1.0f);
    vu0_q last;
    s32 i;

    track->f40 = track->f30;
    track->f30 = down;
    if (reset != 0) {
        track->down = down;
        track->f50 = 0;
    } else {
        f32 stiffness, damping;

        if (dot(track->down, down) < -0.98f) {
            down = nudge(down, vu0_const_x(0x3E4CCCCD));
        }
        stiffness = camera_tracking_stiffness;
        damping = camera_tracking_damping;
        if (camera->mode->f86 == 0x20) {
            stiffness = damping = camera_tracking_slow_spring_rate;
        }
        track->down = camera_spring_vector(track->down, down, &track->f50, stiffness, damping, 0.0f);
        vu0_normalize(&track->down);
    }
    last = track->last_hero_position;
    track->movement = vu0_sub_xyz(hero->position.q, last);
    vu0_store_x_star(&track->movement_distance, length_quad(track->movement));
    track->along_distance = dot(track->movement, down);
    track->along_movement = vu0_resize_at(&down, track->along_distance);
    track->across_direction = vu0_sub_xyz(track->movement, track->along_movement);
    track->across_distance = length_of(track->across_direction);
    track->across_direction = scaled(track->across_direction, 1.0f / track->across_distance);
    track->last_hero_position = hero->position.q;
    if (hero->fFC != 0x50 || hero->f100 == 0x11) {
        vu0_q position = hero->position.q;
        f32 x = vec_x(position);
        f32 y = vec_y(position);

        f32 z = camera_spring_value(track->f10, track->smoothed_height, vec_z(position), 0.0075f, 0.175f, 0.0f);

        track->smoothed_x = x;
        track->smoothed_y = y;
        track->smoothed_height = z;
        track->fC = hero->position.f.z;
    } else {
        track->smoothed_x = vu0_lane_x(hero->position.q);
        track->smoothed_y = vu0_lane_y(hero->position.q);
    }
    for (i = 0; i < 4; i++) {
        track->value_history[i] = track->value_history[i + 1];
    }
    track->value_history[i] = hero->f58;
}
