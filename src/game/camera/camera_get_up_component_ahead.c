/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
    vu0_q up;
} Frame;

typedef struct {
    u8 pad0[0x50];
    void *active_camera;
    u8 pad54[0xC];
    Frame f60;
} Camera;

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

extern void camera_get_target_position(void *, vu0_q *);
extern s32 camera_get_target_ground_point(void *, vu0_q *, s32);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    Vector sum;
    vu0_q products = vu0_mul(a, b);
    s32 acc;

    sum.q = vu0_sum_acc(products, vu0_ones(), acc);
    return vu0_read_x(sum.q);
}

/* Gives the part along the up direction of the place that lies the given distance ahead. */
void camera_get_up_component_ahead(Camera *camera, vu0_q *out, s32 mode, f32 distance) {
    Frame *frame = &camera->f60;
    vu0_q place;
    vu0_q ahead;

    ahead = frame->f20;
    ahead = vu0_scale_xyz(ahead, vu0_float_x(distance));
    if (mode != 0) {
        camera_get_target_ground_point(camera, &place, 1);
    } else {
        camera_get_target_position(camera->active_camera, &place);
    }
    ahead = vu0_add_xyz(ahead, place);
    *out = vu0_scale_xyz(frame->up, vu0_float_x(dot(frame->up, ahead)));
}
