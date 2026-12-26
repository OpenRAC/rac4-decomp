/* cflags: @divpad -mvu0-use-vf0-vf9 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q forward;
    u8 pad10[0x30 - 0x10];
    vu0_q position;
    u8 pad40[0x86 - 0x40];
    s16 kind;
} Object;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Target;

typedef struct {
    u8 pad0[0x104];
    f32 x104;
} Motion;

typedef struct {
    Object *object;
    Target *target;
    f32 distance;
    f32 weight;
} LookUp;

typedef struct {
    u8 pad0[0x40];
    vu0_q position;
    u8 pad50[0x134 - 0x50];
    Motion *motion;
} View;

typedef struct {
    u8 pad0[0x50];
    Object *object;
    u8 pad54[0x150 - 0x54];
    View view;
    u8 pad288[0x400 - 0x150 - sizeof(View)];
    LookUp look;
    u8 pad410[0x470 - 0x410];
} Camera;

extern Camera cameras_l01[];
extern f32 camera_look_up_weight_step_l01;
extern f32 fast_asin(f32);

/* Length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Length of a vector, with the caller's four ones. */
static __inline__ f32 length_with(vu0_q v, vu0_q ones) {
    vu0_q saved[2];
    vu0_q squares = vu0_mul(v, v);

    squares = vu0_reduce_xyz(squares, ones);
    return vu0_read_x(vu0_sqrt_into(squares, saved, squares));
}

/* Dot product of two vectors, with the caller's four ones. */
static __inline__ f32 dot_of(vu0_q a, vu0_q b, vu0_q ones) {
    vu0_q saved[2];

    saved[0] = vu0_reduce_xyz(vu0_mul(a, b), ones);
    return vu0_read_x(saved[0]);
}

/* The z of a vector. */
static __inline__ f32 height_of(const vu0_q *v) {
    return vec_z(*v);
}

/* Offers the camera of a player a look up at a target that is near, above and in front, raising
 * the weight of the look while it holds. */
void camera_offer_look_up(s32 player, Target *target) {
    Camera *camera = &cameras_l01[player];
    Object *object = camera->object;
    LookUp *look;
    View *view;
    vu0_q to_target;
    vu0_q ones;
    f32 distance;
    f32 angle;

    if (object->kind != 0) {
        return;
    }
    view = &camera->view;
    if (0.05f < fabs_asm(view->motion->x104)) {
        return;
    }
    to_target = vu0_copy(vu0_sub_xyz(target->position, view->position));
    look = &camera->look;
    distance = length_of(to_target);
    ones = vu0_ones();
    if (distance < 22.0f && 0.0f < distance && distance < look->distance && height_of(&to_target) > 0.0f) {
        angle = 1.5707964f - fast_asin(dot_of(object->forward, to_target, ones) / distance);
        if (angle < 1.1170107f) {
            vu0_q from_eye = vu0_sub_xyz(target->position, object->position);

            distance = length_with(from_eye, ones);
            if (distance == 0.0f) {
                distance = 0.0001f;
            }
            angle = 1.5707964f - fast_asin(dot_of(object->forward, from_eye, ones) / distance);
            if (angle < 0.62831855f) {
                f32 weight = look->weight + camera_look_up_weight_step_l01;
                look->distance = distance;
                look->target = target;
                look->object = object;
                look->weight = weight < 1.0f ? weight : 1.0f;
            }
        }
    }
}
