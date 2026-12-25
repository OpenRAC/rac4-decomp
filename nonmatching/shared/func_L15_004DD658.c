/* Not matching yet: BYTES 177/2140 (61 words differ) (tools/try_func.py func_L15_004DD658 --diff). Not part of the build. */
/* cflags: -G16 @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

/* An axis of the camera. */
typedef struct {
    vu0_q f0;
    u8 pad10[0x460];
} Slot;

/* The square being drawn: its corners, their colours and their places in the texture. */
typedef struct {
    vu0_q *corners;
    u32 *colors;
    f32 *texcoords;
} Square;

extern void func_0044DAB0(void *, s32);
extern s32 D_0021DD9C;
extern s32 D_002202F8;
extern Square D_00222490;
extern vu0_q D_0022CCC0[];
extern Slot D_0022CF50[];
extern vu0_q D_003AAE60[];

/* The quaternion of a turn around a unit axis, from half the angle. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(half, vf15);

    return vu0_sub_y_w(vu0_axis_xyz(axis, lanes), vu0_clear(), lanes);
}

/* A point turned and moved by a matrix. */
static __inline__ void transform(vu0_q *out, const vu0_q *point, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*point, m);
    *out = r[0];
}

/* A vector scaled to a length, taken by value; a zero vector stays zero. */
static __inline__ vu0_q resize_value(vu0_q v, f32 length, s32 *acc) {
    vu0_q out, r, product, weight, sum, scale, saved[2];
    s32 word, state;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    word = vu0_word(length);
    sum = vu0_sum_acc(product, weight, *acc);
    scale = vu0_word_x(word);
    r = v;
    vu0_rsqrt_by(scale, sum, state);
    saved[0] = sum;
    if (vu0_low_word(sum)) {
        vu0_resize_product(out, r, state);
    } else {
        out = vu0_clear_xyz(v);
    }
    return out;
}

/* Turns a vector by the quaternion of half a turn. */
static __inline__ void turn_by(vu0_q *v, const vu0_q *quat, s32 *acc) {
    *v = vu0_spin_acc(*v, vu0_scale(*quat, vu0_root2_x()), *acc);
}

/* The same for the first turn, right behind the cross products. */
static __inline__ void turn_first(vu0_q *v, const vu0_q *quat, s32 *acc) {
    *v = vu0_spin_on_acc(*v, vu0_scale(*quat, vu0_root2_x()), *acc);
}

/* Draws a square at a point, turned to the camera and by a random angle. */
static __inline__ void draw_square(const vu0_q *position, f32 angle, f32 height, f32 width, f32 distance) {
    vu0_q m[4];
    s32 i;
    vu0_q way, across, top, quat, side, high;
    s32 acc;

    way = vu0_sub_xyz(D_0022CCC0[0], *position);
    vu0_normalize(&way);
    quat = axis_quat(way, angle * 0.5f);
    across = vu0_cross_acc(way, D_0022CF50[D_0021DD9C].f0, way, acc); top = vu0_cross_acc(across, way, across, acc);
    turn_first(&way, &quat, &acc);
    turn_by(&across, &quat, &acc);
    turn_by(&top, &quat, &acc);
    side = across = resize_value(across, width, &acc);
    top = vu0_resize_at_acc(&top, height, &acc);
    high = top;
    top = vu0_resize_at_acc(&way, distance, &acc);
    across = vu0_add_xyz(top, *position);
    m[3] = vu0_set_w(across, vu0_unit_r());
    m[1] = side;
    m[2] = high;
    m[0] = way;
    for (i = 0; i < 4; i++) {
        transform(&D_00222490.corners[i], &D_003AAE60[i], m);
    }
    D_002202F8 |= 1;
    func_0044DAB0(&D_00222490, 1);
}

/* FAKEMATCH: the disc saves $s3, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L15_004DD658(s32 rate, vu0_q position, f32 time, f32 angle, f32 height, f32 width, f32 distance)
    __attribute__((register_precision(s3, 128)));

/* Draws a square with moving pictures that faces the camera at a point: the current picture fades out while the next one fades in. */
void func_L15_004DD658(s32 rate, vu0_q position, f32 time, f32 angle, f32 height, f32 width, f32 distance) {
    f32 at = time * 16.0f * (f32)rate;
    s32 step = (s32)at;
    s32 picture = step & 0xF;
    f32 part = at - (f32)step;
    u32 color = D_00222490.colors[0];
    u32 rgb = color & 0xFFFFFF;
    s32 alpha = color >> 24;
    s32 next;
    u32 *to;
    f32 *place;
    f32 y, bottom, right;
    f32 x;

    next = (picture + 1) % 16;
    to = D_00222490.colors;
    *to++ = rgb | ((s32)((f32)alpha * (1.0f - part)) << 24);
    *to++ = rgb | ((s32)((f32)alpha * (1.0f - part)) << 24);
    *to++ = rgb | ((s32)((f32)alpha * (1.0f - part)) << 24);
    *to++ = rgb | ((s32)((f32)alpha * (1.0f - part)) << 24);
    x = (f32)(picture % 4) * 0.25f;
    right = x + 0.25f;
    y = (f32)(picture >> 2) * 0.25f;
    bottom = y + 0.25f;
    place = D_00222490.texcoords;
    *place++ = right;
    *place++ = y;
    *place++ = right;
    *place++ = bottom;
    *place++ = x;
    *place++ = y;
    *place++ = x;
    *place++ = bottom;
    draw_square(&position, angle, height, width, distance);
    to = D_00222490.colors;
    *to++ = rgb | ((s32)((f32)alpha * part) << 24);
    *to++ = rgb | ((s32)((f32)alpha * part) << 24);
    *to++ = rgb | ((s32)((f32)alpha * part) << 24);
    *to++ = rgb | ((s32)((f32)alpha * part) << 24);
    x = (f32)(next % 4) * 0.25f;
    right = x + 0.25f;
    y = (f32)(next >> 2) * 0.25f;
    bottom = y + 0.25f;
    place = D_00222490.texcoords;
    *place++ = right;
    *place++ = y;
    *place++ = right;
    *place++ = bottom;
    *place++ = x;
    *place++ = y;
    *place++ = x;
    *place++ = bottom;
    draw_square(&position, angle, height, width, distance + 0.0001f);
}
