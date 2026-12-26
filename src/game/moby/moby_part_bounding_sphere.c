/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[6];
    s16 first_bone;
    u8 pad8[6];
    s16 second_bone;
} Bounds;
typedef union { s64 packed[2]; Bounds b; } Entry;
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    u8 *class_data;
    u8 pad28[0x30];
    vu0_q (*joint_matrices)[4];
    u8 pad5C[0x14];
    f32 f70;
    u8 pad74[0x4C];
    vu0_q fC0[3];
} Moby;

extern void vector_unpack_shorts(vu0_q *, s64);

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
void moby_part_bounding_sphere(Moby *moby, s32 part, vu0_q *sphere) {
    vu0_q temp[1];
    vu0_q middle;
    f32 radius;
    const vu0_q *axes;
    vu0_q corner_low;
    vu0_q corner_high;
    Entry *entry = (Entry *)moby->class_data + moby->class_data[0x2C];

    entry += part + 4;
    vector_unpack_shorts(&corner_low, entry->packed[0]);
    vector_unpack_shorts(&corner_high, entry->packed[1]);
    corner_low = as_point(corner_low);
    corner_high = as_point(corner_high);
    if (entry->b.first_bone >= 0) {
        axes = (const vu0_q *)((entry->b.first_bone << 6) + (u32)moby->joint_matrices);
        temp[0] = vu0_turn4(corner_low, axes);
        corner_low = temp[0];
    }
    if (entry->b.second_bone >= 0) {
        axes = (const vu0_q *)((entry->b.second_bone << 6) + (u32)moby->joint_matrices);
        temp[0] = vu0_turn4(corner_high, axes);
        corner_high = temp[0];
    }
    corner_low = vu0_scale_xyz(corner_low, vu0_float_x(moby->f70 * 0.0009765625f));
    corner_high = vu0_scale_xyz(corner_high, vu0_float_x(moby->f70 * 0.0009765625f));
    turn_both(&corner_low, &corner_high, moby->fC0);
    corner_low = vu0_add_xyz(corner_low, moby->position);
    corner_high = vu0_add_xyz(corner_high, moby->position);
    middle = vu0_add_xyz(corner_low, corner_high);
    middle = vu0_scale_xyz(middle, vu0_const_x(0x3F000000));
    *sphere = middle;
    radius = distance(*sphere, corner_low);
    *sphere = vu0_set_w(*sphere, vu0_w_float(radius));
}
