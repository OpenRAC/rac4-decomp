/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q q;
} Vector;

/* What the camera follows, with the springs that move it. */
typedef struct {
    vu0_q f0;
    vu0_q f10;
    u8 pad20[0x20];
    vu0_q f40;
    vu0_q pivot;
    vu0_q f60;
    u8 pad70[0x20];
    vu0_q flat_velocity;
    vu0_q rise_velocity;
    u8 padB0[0x20];
    f32 height;
    u8 padD4[0xF8 - 0xD4];
    u8 blend_frames;
    u8 blend_rising;
    u8 padFA[2];
    f32 flat_gain;
    f32 flat_damping;
    f32 rise_gain;
    f32 rise_damping;
    s16 spring_frames;
    u8 pad10E[2];
    f32 f110;
    u8 pad114[0xC];
} CameraLookPoint;

typedef struct {
    u8 pad0[0x30];
    f32 height;
} CameraArm;

typedef struct {
    u8 pad0[0x60];
    CameraLookPoint look_point;
    CameraArm arm;
    u8 pad1B4[0x24C - 0x1B4];
    f32 f24C;
    f32 f250;
    f32 f254;
} CameraFollowData;

typedef struct {
    u8 pad0[0x70];
    CameraFollowData *follow_data;
    u8 pad74[0x20];
    s32 player_index;
} Camera;

typedef struct {
    u8 pad0[0x20];
    vu0_q up;
    vu0_q f30;
    u8 pad40[0xB0];
} PlayerCameraBasis;

typedef struct {
    u8 pad0[0xF0];
    s32 fF0;
    u8 padF4[0x10];
    s32 f104;
    u8 pad108[0x12B - 0x108];
    u8 f12B;
    u8 f12C;
    u8 pad12D[6];
    u8 f133;
} Hero;

typedef struct {
    u8 pad0[0x50];
    Camera *camera;
    u8 pad54[0xC];
    PlayerCameraBasis f60;
    Hero f150;
    u8 pad284[0x470 - 0x284];
} Player;

extern Player mp_players[];
extern s32 camera_collision_flags[2];
extern vu0_q coll_hit_point[];
extern void camera_get_target_position(Camera *, vu0_q *);
extern void follow_camera_update_vertical(Camera *, vu0_q *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern s32 timer_tick_byte(void *);
extern void player_move_anim_update(Camera *);
extern void camera_aim_spring(Camera *, vu0_q *);
extern void camera_follow_override_height(s32, f32, f32);
extern vu0_q vector_spring_towards(vu0_q, vu0_q, vu0_q *, f32, f32, f32);

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* The length of a vector. */
static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved);
}

/* The length of a vector in x; the other lanes are 1. */
static __inline__ vu0_q length_in_ones(vu0_q v) {
    return vu0_sqrt_ones(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()));
}

/* The offset of 20 along an axis. */
static __inline__ vu0_q reach(vu0_q axis) {
    return vu0_scale_xyz(axis, vu0_const_x(0x41A00000));
}

/* Lifts v to other when it lies lower along the axis. */
static __inline__ void lift(vu0_q *v, vu0_q *other, vu0_q axis) {
    vu0_q saved[1];
    f32 there, here;
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(*other, axis), vu0_ones(), acc);
    there = vu0_read_x(saved[0]);
    saved[0] = vu0_sum_acc(vu0_mul(*v, axis), vu0_ones(), acc);
    here = vu0_read_x(saved[0]);
    if (there > here) {
        *v = *other;
    }
}

/* Moves a player's follow camera for a frame: its springs ease the two parts of the offset, then it looks 20 up and 20 down
 * along the up axis and keeps the eye clear of what it finds there. */
void camera_follow_update_position(Camera *camera) {
    Vector hero, wanted, offset, start, end, flat, part;
    CameraFollowData *data = camera->follow_data;
    CameraLookPoint *follow = &data->look_point;
    CameraArm *tuning = &data->arm;
    Player *player = &mp_players[camera->player_index];
    PlayerCameraBasis *view = &player->f60;
    Hero *control = &player->f150;
    vu0_q high, up;
    f32 clearance, distance, eye, share;
    CameraFollowData *own;

    camera_get_target_position(camera, &hero.q);
    player_move_anim_update(camera);
    follow_camera_update_vertical(camera, &wanted.q);
    data->look_point.f10 = wanted.q;
    up = vu0_scale_xyz(view->f30, vu0_float_x(dot(view->f30, follow->f60)));
    flat.q = follow->f60;
    flat.q = vu0_sub_xyz(flat.q, up);
    vu0_store_x(&follow->f110, length_in_ones(vu0_sub_xyz(up, follow->f10)));
    part.q = vector_spring_towards(up, follow->f10, &follow->rise_velocity, follow->rise_gain, follow->rise_damping, 0.0f);
    flat.q = vector_spring_towards(flat.q, follow->f0, &follow->flat_velocity, follow->flat_gain, follow->flat_damping, 0.0f);
    flat.q = vu0_add_xyz(flat.q, part.q);
    follow->f60 = flat.q;
    follow->f0 = vu0_add_xyz(follow->f0, follow->f10);
    offset.q = vu0_scale_xyz(view->up, vu0_load_x(follow->height));
    if (follow->blend_rising) {
        follow->blend_frames++;
        follow->blend_frames = (follow->spring_frames < follow->blend_frames) ? follow->spring_frames : follow->blend_frames;
        follow->f40 = vu0_add_xyz(offset.q, vu0_lerp_xyz(follow->f0, follow->f60, vu0_float_x((f32)follow->blend_frames / (f32)follow->spring_frames)));
    } else {
        timer_tick_byte(&follow->blend_frames);
        share = (f32)follow->blend_frames / (f32)follow->spring_frames;
        follow->f40 = vu0_add_xyz(offset.q, vu0_lerp_xyz(follow->f0, follow->f60, vu0_float_x(share)));
    }
    camera_aim_spring(camera, &offset.q);
    if (control->f12C && control->f133) {
        offset.q = vu0_scale_xyz(view->up, vu0_const_x(0x40000000));
    } else if (control->f12B == 1) {
        offset.q = vu0_scale_xyz(view->up, vu0_const_x(0x3ECCCCCD));
    } else if (control->f104 == 17) {
        offset.q = 0;
    } else {
        offset.q = vu0_scale_xyz(view->up, vu0_const_x(0x3F000000));
    }
    start.q = vu0_add_xyz(hero.q, offset.q);
    offset.q = vu0_scale_xyz(view->up, vu0_load_x(tuning->height));
    follow->pivot = vu0_add_xyz(offset.q, follow->f0);
    own = mp_players[camera->player_index].camera->follow_data;
    clearance = own->f254 * own->f24C * (own->f250 - 1.0f) + 0.35f;
    end.q = reach(view->up);
    end.q = vu0_add_xyz(start.q, end.q);
    if (coll_test_line(&start.q, &end.q, camera_collision_flags[camera->player_index], control->fF0, 0)) {
        high = coll_hit_point[0];
    } else {
        high = end.q;
    }
    end.q = reach(view->up);
    end.q = vu0_sub_xyz(start.q, end.q);
    if (coll_test_line(&start.q, &end.q, camera_collision_flags[camera->player_index], control->fF0, 0)) {
        end.q = coll_hit_point[0];
    }
    distance = vu0_read_x(length(vu0_sub_xyz(end.q, high)));
    if (distance < clearance + clearance) {
        vu0_q middle = vu0_scale_xyz(vu0_add_xyz(high, end.q), vu0_const_x(0x3F000000));
        follow->pivot = middle;
        camera_follow_override_height(camera->player_index, dot(vu0_sub_xyz(middle, follow->f0), view->up), 0.006f);
        return;
    }
    distance = vu0_read_x(length(vu0_sub_xyz(high, follow->f0)));
    eye = tuning->height;
    if (distance <= eye + clearance) {
        vu0_q middle = vu0_sub_xyz(high, vu0_scale_xyz(view->up, vu0_float_x(clearance)));
        follow->pivot = middle;
        camera_follow_override_height(camera->player_index, dot(vu0_sub_xyz(middle, follow->f0), view->up), 0.006f);
        return;
    }
    lift(&end.q, &follow->f0, view->f30);
    offset.q = vu0_scale_xyz(view->up, vu0_float_x(eye));
    follow->pivot = vu0_add_xyz(offset.q, end.q);
}
