/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    s32 collision;
} Class;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[4];
    Class *class_data;
    u8 pad28[0x98 - 0x28];
    s32 collision;
    u8 pad9C[0xC0 - 0x9C];
    vu0_q basis[3];
    f32 rotation[4];
} Moby;

typedef struct {
    vu0_q turn;
    u8 pad10[0x30];
} Joint;

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    u8 pad0C[0x28 - 0xC];
    f32 f28;
    f32 f2C;
    u8 pad30[0xD0 - 0x30];
    Moby *parts[8];
    Joint joints[4];
    u8 pad1F0[0x220 - 0x1F0];
    f32 leg_yaw[4];
    u8 pad230[0x2C8 - 0x230];
    f32 f2C8[4];
} Legs;

extern f32 math_atan2(f32, f32);
extern f32 fast_asin(f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_wrap_floor(f32);
extern f32 angle_add(f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern void moby_update_bounds(Moby *);

/* A vector (x, y, z) built from three floats. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

#define sin_cos_acc(angle, pair, vf15, acc) vu0_lanes_xy(vu0_c60_acc(angle, vf15, acc), pair)

/* Builds a three-row rotation basis from three angles about x, y and z. */
static __inline__ void euler_basis(Moby *part, const f32 *angle, s32 *acc) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    sin_cos_acc(angle[0], sc, vf15, *acc);
    sx = sc[0];
    cx = sc[1];
    sin_cos_acc(angle[1], sc, vf15, *acc);
    sy = sc[0];
    cy = sc[1];
    sin_cos_acc(angle[2], sc, vf15, *acc);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = make_row(cy * cz, cy * sz, -sy);
    part->basis[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    part->basis[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* The basis of a turn by angle about any axis of length 1. */
static __inline__ void axis_basis(vu0_q *m, vu0_q axis, f32 angle) {
    f32 sc[2];
    s32 vf15;
    f32 x, y, z;
    f32 s, c;
    f32 xx, yy, zz;

    y = vec_y(axis);
    x = vec_x(axis);
    z = vec_z(axis);
    xx = x * x;
    yy = y * y;
    zz = z * z;
    vu0_sin_cos(angle, sc, vf15);
    s = sc[0];
    c = sc[1];
    m[0] = make_row(xx + (1.0f - xx) * c, x * y * (1.0f - c) + z * s, x * z * (1.0f - c) - y * s);
    m[1] = make_row(x * y * (1.0f - c) - z * s, yy + (1.0f - yy) * c, y * z * (1.0f - c) + x * s);
    m[2] = make_row(x * z * (1.0f - c) + y * s, y * z * (1.0f - c) - x * s, zz + (1.0f - zz) * c);
}

/* Turns the three rows of a basis by another basis. */
static __inline__ void turn_basis(vu0_q *m, const vu0_q *by) {
    vu0_q x = by[0];
    vu0_q y = by[1];
    vu0_q z = by[2];
    s32 acc;
    vu0_q a = m[0];
    vu0_q b = m[1];
    vu0_q c = m[2];

    m[0] = vu0_turn_row(a, x, y, z, acc);
    m[1] = vu0_turn_row(b, x, y, z, acc);
    m[2] = vu0_turn_row(c, x, y, z, acc);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* The length of the x and y parts of a vector. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* (0, 0, 1, 0) by way of the stack. */
static __inline__ vu0_q z_axis(void) {
    vu0_q axis[1];

    axis[0] = vu0_rotated_axis();
    return axis[0];
}

/* The scalar product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b, s32 *acc) {
    vu0_q saved[1];

    saved[0] = vu0_sum_after(vu0_mul(a, b), vu0_ones(), *acc);
    return vu0_read_x(saved[0]);
}

/* Puts one leg between its hip and its foot: bends the knee by the law of cosines and turns the upper part to match. Tells whether the foot was in reach. */
s32 walker_leg_solve(Moby *moby, Legs *legs, s32 index, const vu0_q *hip, vu0_q *foot) {
    Moby *part = legs->parts[index];
    s32 reached;
    vu0_q way;
    vu0_q from;
    vu0_q dir;
    f32 length;
    f32 lower;
    f32 slope;
    f32 bend;
    f32 turn;
    f32 limit;
    vu0_q *basis;
    Joint *joint;
    f32 x;
    f32 square;
    f32 power;
    f32 inverse;
    s32 vf15;
    s32 acc;

    part->position = *hip;
    from = *hip;
    way = vu0_sub_xyz(*foot, from);
    length = length_of(way);
    reached = 1;
    square = legs->f04 * legs->f04 + legs->f08 * legs->f08 -
             (legs->f04 + legs->f04) * legs->f08 * vec_x(vu0_call_c78_lo(legs->f28 - legs->f2C8[index], vf15));
    lower = sqrt_asm(square);
    inverse = 1.0f / length;
    dir = vu0_scale_xyz(way, vu0_float_x(inverse));
    limit = lower - legs->f00 + 0.03f;
    if (length < limit) {
        length = limit;
        way = vu0_scale_xyz(dir, vu0_float_x(length));
        *foot = vu0_add_xyz(*hip, way);
    } else if (lower + legs->f00 - 0.03f < length) {
        length = lower + legs->f00 + 0.03f;
        reached = 0;
        way = vu0_scale_xyz(dir, vu0_float_x(length));
        *foot = vu0_add_xyz(*hip, way);
    }
    part->rotation[2] = math_atan2(vec_x(way), vec_y(way));
    slope = -math_atan2(length_xy(way), vec_z(way));
    basis = part->basis;
    turn = 1.5707964f;
    power = lower * lower;
    x = legs->f00 * legs->f00 - power + length * length;
    x /= (legs->f00 + legs->f00) * length;
    part->rotation[1] = angle_sub(slope, turn - fast_asin(x));
    x = legs->f00 * legs->f00 + power - length * length;
    x /= legs->f00 * lower + legs->f00 * lower;
    bend = angle_wrap_floor(fast_asin(x) + turn);
    power += legs->f04 * legs->f04;
    power -= legs->f08 * legs->f08;
    x = power / ((lower + lower) * legs->f04);
    turn -= fast_asin(x);
    turn -= legs->f2C;
    bend += turn;
    joint = &legs->joints[index];
    joint->turn = vu0_axis_quat_of(1, bend);
    part->rotation[0] = 0.0f;
    euler_basis(part, part->rotation, &acc);
    {
        vu0_q m[3];
        f32 up = dot(z_axis(), dir, &acc);
        f32 t = angle_sub(part->rotation[2], angle_add(legs->leg_yaw[index], moby->rotation[2]));
        f32 square2 = t * 0.31830987f;

        square2 = square2 * square2 * 3.1415927f;
        if (t < 0.0f) {
            square2 = -square2;
        }
        axis_basis(m, dir, lerp_float(square2, t, up * up));
        turn_basis(basis, m);
    }
    part->collision = part->class_data->collision;
    moby_update_bounds(part);
    part->collision = 0;
    return reached;
}
