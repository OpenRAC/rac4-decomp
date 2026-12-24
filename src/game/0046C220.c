/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[6];
    s16 f6;
    u8 pad8[6];
    s16 fE;
} Bounds;
typedef union { s64 packed[2]; Bounds b; } Entry;
typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    u8 *f24;
    u8 pad28[0x30];
    vu0_q (*f58)[4];
    u8 pad5C[0x14];
    f32 f70;
    u8 pad74[0x4C];
    vu0_q fC0[3];
} Moby;

extern void func_004538E0(vu0_q *, s64);

/* A point: w is 1. */
static __inline__ vu0_q as_point(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Turns two vectors by the same rows. */
static __inline__ void turn_both(vu0_q *a, vu0_q *b, const vu0_q *m) {
    s32 acc;

    *a = vu0_turn_acc(*a, m, acc);
    *b = vu0_turn_acc(*b, m, acc);
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    a = vu0_sub_xyz(a, b);
    a = vu0_mul(a, a);
    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(a, vu0_ones()), saved));
}

/* The sphere round one part of a moby: half way between the two corners of its box, moved by the bones they hang on. */
void func_0046C220(Moby *moby, s32 index, vu0_q *sphere) {
    vu0_q temp[1];
    vu0_q middle;
    f32 radius;
    const vu0_q *axes;
    vu0_q low;
    vu0_q high;
    Entry *entry = (Entry *)moby->f24 + moby->f24[0x2C];

    entry += index + 4;
    func_004538E0(&low, entry->packed[0]);
    func_004538E0(&high, entry->packed[1]);
    low = as_point(low);
    high = as_point(high);
    if (entry->b.f6 >= 0) {
        axes = (const vu0_q *)((entry->b.f6 << 6) + (u32)moby->f58);
        temp[0] = vu0_turn4(low, axes);
        low = temp[0];
    }
    if (entry->b.fE >= 0) {
        axes = (const vu0_q *)((entry->b.fE << 6) + (u32)moby->f58);
        temp[0] = vu0_turn4(high, axes);
        high = temp[0];
    }
    low = vu0_scale_xyz(low, vu0_float_x(moby->f70 * 0.0009765625f));
    high = vu0_scale_xyz(high, vu0_float_x(moby->f70 * 0.0009765625f));
    turn_both(&low, &high, moby->fC0);
    low = vu0_add_xyz(low, moby->f10);
    high = vu0_add_xyz(high, moby->f10);
    middle = vu0_add_xyz(low, high);
    middle = vu0_scale_xyz(middle, vu0_const_x(0x3F000000));
    *sphere = middle;
    radius = distance(*sphere, low);
    *sphere = vu0_set_w(*sphere, vu0_w_float(radius));
}
