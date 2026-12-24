/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x9B];
    s16 fBC;
} Type1;
typedef struct {
    Type1 *f0;
    s32 f4;
    s32 f8;
    f32 fC;
} Type2;
typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    vu0_q f20;
    Type2 f30;
} Type3;
extern f32 func_004725D8(f32, f32);
extern void func_0046C978(Type1 *, s32, vu0_q *);
extern void func_00490AC8(Type3 *);

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q to = *b;

    return length(vu0_sub_xyz(*a, to));
}

/* The point of the moby that the streak starts at. */
static __inline__ void find_point(Type2 *data, vu0_q *out) {
    if (data->f4 > 0) {
        func_0046C978(data->f0, data->f4, out);
    } else {
        *out = data->f0->f10;
    }
}

/* Keeps the head on the object's point with a flickering width and drags the tail at most 1.5 behind it. */
void func_L00_00611B98(Type3 *p) {
    Type2 *data = &p->f30;
    Type1 *moby = data->f0;
    vu0_q offset;
    f32 width;
    f32 tail;

    if (moby == 0 || moby->fBC != data->f8 || moby->f20 == 0xFE || moby->f20 == 0xFD) {
        func_00490AC8(p);
        return;
    }
    width = data->fC * func_004725D8(0.5f, 1.0f);
    tail = vu0_lane_w(p->f20);
    offset = p->f10;
    find_point(data, &p->f10);
    if (distance(&p->f10, &p->f20) > 1.5f) {
        offset = vu0_sub_xyz(offset, p->f10);
        offset = vu0_resize_at(&offset, 1.5f);
        p->f20 = vu0_add_xyz(p->f10, offset);
    }
    p->f10 = vu0_set_w(p->f10, vu0_w_float(width));
    p->f20 = vu0_set_w(p->f20, vu0_w_float(tail));
}
