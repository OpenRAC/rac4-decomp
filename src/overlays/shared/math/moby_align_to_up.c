/* cflags: -mvu0-use-vf0-vf9 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad0[0x20];
    vu0_q f20[4];
    u8 pad60[0xB0 - 0x60];
    vu0_q rotation;
    u8 padC0[4];
    f32 fC4;
} Moby;

extern f32 math_atan2(f32, f32);
extern f32 angle_spring_step(f32 *, f32 *, s32, f32, f32, f32, f32);
extern void matrix_get_euler_angles(vu0_q *, vu0_q *);

/* The dot product of two vectors. */
static __inline__ f32 stored_dot(vu0_q a, vu0_q b) {
    s32 acc;

    return vu0_stored_x(vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc));
}

/* The cross product of two vectors, with w of the second. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* One row of a matrix. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_pair_mixed(z, 0.0f));
}

/* A rotation matrix by three angles in turn, transposed; call gives the sine and cosine of the first. */
#define euler_basis(m, x, y, z, call) \
    { \
        s32 vf15; \
        f32 sc[2]; \
        f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy; \
        vu0_q lanes; \
 \
        lanes = call; \
        cx = vec_x(__builtin_prot3w(lanes)); \
        sc[0] = vec_x(lanes); \
        sc[1] = cx; \
        sx = sc[0]; \
        lanes = vu0_c60_acc(y, vf15, acc); \
        sc[0] = vec_x(lanes); \
        sc[1] = vec_x(__builtin_prot3w(lanes)); \
        sy = sc[0]; \
        cy = sc[1]; \
        lanes = vu0_c60_acc(z, vf15, acc); \
        sc[0] = vec_x(lanes); \
        sc[1] = vec_x(__builtin_prot3w(lanes)); \
        sz = sc[0]; \
        cz = sc[1]; \
        sxsy = sx * sy; \
        cxsy = cx * sy; \
        m[0] = make_row(cy * cz, cz * sxsy + cx * sz, -cxsy * cz + sx * sz); \
        m[1] = make_row(-cy * sz, cx * cz - sxsy * sz, cz * sx + cxsy * sz); \
        m[2] = make_row(sy, -cy * sx, cx * cy); \
        vu0_store_unit(&m[3]); \
    }

/* Turns a matrix by another one. */
#define turn_matrix(m, by) \
    { \
        vu0_q a_ = m[0], b_ = m[1], c_ = m[2], d_ = m[3]; \
        vu0_q x_ = by[0], y_ = by[1], z_ = by[2], w_ = by[3]; \
 \
        m[0] = vu0_turn4_row(a_, x_, y_, z_, w_, acc); \
        m[1] = vu0_turn4_row(b_, x_, y_, z_, w_, acc); \
        m[2] = vu0_turn4_row(c_, x_, y_, z_, w_, acc); \
        m[3] = vu0_turn4_row(d_, x_, y_, z_, w_, acc); \
    }

/* A vector that is also left in the frame. */
static __inline__ vu0_q stored(vu0_q v) {
    vu0_q out[1];

    out[0] = v;
    return v;
}

/* Turns an object's matrix so that its up axis stands along the given one, then to the wanted heading, and gives the angles. */
void moby_align_to_up(Moby *moby, vu0_q *up, vu0_q *matrix, f32 a, f32 b, f32 c, vu0_q *angles) {
    vu0_q yaw[4];
    vu0_q roll[4];
    f32 angle[3];
    f32 heading = 0.0f;
    f32 dot, tilt, rest;
    f32 around;
    f32 lean;
    vu0_q side;
    s32 acc;

    matrix[0] = moby->f20[0];
    matrix[1] = moby->f20[1];
    matrix[2] = moby->f20[2];
    matrix[3] = moby->f20[3];
    dot = stored_dot(*up, matrix[2]);
    rest = 1.0f - dot * dot;
    tilt = math_atan2(dot, sqrt_asm(rest));
    side = cross(matrix[2], *up);
    if (vec_z(side) < 0.99f) {
        around = math_atan2(vec_x(side), vec_y(side));
        angle[0] = 0.0f;
        angle[1] = 0.0f;
        angle[2] = -around;
        euler_basis(roll, angle[0], angle[1], angle[2], vu0_c60_acc(angle[0], vf15, acc));
        turn_matrix(matrix, roll);
        side = stored(vu0_turn4_row(side, roll[0], roll[1], roll[2], roll[3], acc));
        lean = math_atan2(vec_z(side), vec_x(side));
        angle[0] = 0.0f;
        angle[1] = -lean;
        angle[2] = 0.0f;
        euler_basis(yaw, angle[0], angle[1], angle[2], vu0_call_c60(angle[0], vf15));
        turn_matrix(matrix, yaw);
        side = stored(vu0_turn4_row(side, yaw[0], yaw[1], yaw[2], yaw[3], acc));
    } else {
        around = 0.0f;
        lean = 0.0f;
    }
    if (angles) {
        angle[0] = 0.0f;
        angle[1] = 0.0f;
        angle[2] = tilt;
    } else {
        angle_spring_step(&heading, &moby->fC4, 0, tilt, a, b, c);
        angle[0] = 0.0f;
        angle[1] = 0.0f;
        angle[2] = heading;
    }
    euler_basis(roll, angle[0], angle[1], angle[2], vu0_c60_acc(angle[0], vf15, acc));
    turn_matrix(matrix, roll);
    angle[1] = lean;
    angle[2] = 0.0f;
    euler_basis(yaw, angle[0], angle[1], angle[2], vu0_c60_acc(angle[0], vf15, acc));
    turn_matrix(matrix, yaw);
    angle[1] = 0.0f;
    angle[2] = around;
    euler_basis(roll, angle[0], angle[1], angle[2], vu0_c60_acc(angle[0], vf15, acc));
    turn_matrix(matrix, roll);
    if (angles) {
        matrix_get_euler_angles(matrix, angles);
    } else {
        matrix_get_euler_angles(matrix, &moby->rotation);
    }
}
