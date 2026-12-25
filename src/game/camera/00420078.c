/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
    vu0_q f30;
} Frame;

typedef struct {
    u8 pad0[0x50];
    void *f50;
    u8 pad54[0xC];
    Frame f60;
} Camera;

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

extern void func_0041FD80(void *, vu0_q *);
extern s32 func_0041FDB8(void *, vu0_q *, s32);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    Vector sum;
    vu0_q products = vu0_mul(a, b);
    s32 acc;

    sum.q = vu0_sum_acc(products, vu0_ones(), acc);
    return vu0_read_x(sum.q);
}

/* Gives the part along the up direction of the place that lies the given distance ahead. */
void func_00420078(Camera *camera, vu0_q *out, s32 mode, f32 distance) {
    Frame *frame = &camera->f60;
    vu0_q place;
    vu0_q ahead;

    ahead = frame->f20;
    ahead = vu0_scale_xyz(ahead, vu0_float_x(distance));
    if (mode != 0) {
        func_0041FDB8(camera, &place, 1);
    } else {
        func_0041FD80(camera->f50, &place);
    }
    ahead = vu0_add_xyz(ahead, place);
    *out = vu0_scale_xyz(frame->f30, vu0_float_x(dot(frame->f30, ahead)));
}
