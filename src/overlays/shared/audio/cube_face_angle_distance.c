/* cflags: @divpad -mvu0-use-vf0-vf6 -fno-rerun-loop-opt -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

extern vu0_q cube_corner_positions[8];
extern const s32 cube_face_shared_axis_table[6][6];
extern const s32 cube_face_shared_corner_table[6][6];
extern const s32 cube_face_between_faces_table[6][2];
s32 cube_face_corners_initialized = 0;
extern vu0_q D_L00_004AB7B0[];
vu0_q *cube_face_normals = D_L00_004AB7B0;

/* The unit vector of v, made in the parameter. */
static __inline__ vu0_q unit_of(vu0_q v, vu0_q *saved) {
    vu0_normalize_in_hi(&v, saved);
    return v;
}

/* The unit vector of v, made in a vector of its own. */
static __inline__ vu0_q new_unit(vu0_q v, vu0_q *saved) {
    vu0_q unit;
    vu0_q *at = &unit;

    unit = v;
    vu0_normalize_in_hi(at, saved);
    return unit;
}

/* The unit vector of v, with slots of its own. */
static __inline__ vu0_q direction(vu0_q v) {
    vu0_normalize_slot(&v);
    return v;
}

/* The dot product of two vectors; its sum stays in the caller's slot. */
static __inline__ f32 dot_in(vu0_q a, vu0_q b, vu0_q *saved) {
    saved[0] = vu0_sum_hi(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* One minus the cosine between two unit vectors. */
static __inline__ f32 away_in(vu0_q a, vu0_q b, vu0_q *saved) {
    saved[0] = vu0_sum_hi(vu0_mul(a, b), vu0_ones());
    return 1.0f - vu0_read_x(saved[0]);
}

/* dot_in for two vectors in memory. */
static __inline__ f32 dot_at(const vu0_q *a, const vu0_q *b, vu0_q *saved) {
    return dot_in(*a, *b, saved);
}

/* The cosine of the angle between two vectors of any length. */
static __inline__ f32 cosine(vu0_q a, vu0_q b, vu0_q *saved) {
    return dot_in(direction(a), new_unit(b, saved), saved);
}

/* Opposite faces have the numbers 2n and 2n + 1. */
static __inline__ s32 is_opposite(s32 face, s32 other) {
    return abs(face - other) == 1;
}

/* Sets one lane, picked by its number, to zero. */
static __inline__ void clear_lane(f32 *v, s32 axis) {
    v += axis;
    *v = 0.0f;
}

/* How far two points on the faces of a cube are turned from each other, as one minus a cosine. Points on faces that
 * share an edge are measured in one step at the corner between them; points on opposite faces go over either of the two
 * faces between, and the shorter way counts. */
f32 cube_face_angle_distance(Vec *from, Vec *to, s32 unused, s32 face, s32 other) {
    f32 turned = 0.0f;
    s32 corner;
    Vec way, offset;
    vu0_q saved[2];
    vu0_q second, third, unit;

    if (cube_face_corners_initialized == 0) {
        vu0_q *put = cube_corner_positions;
        vu0_q near, far, right_up, left_up, right_down, left_down;

        near = vu0_z_const(0x3F800000);
        right_up = vu0_xy_const(0x3F800000, 0x3F800000);
        *put++ = vu0_join(right_up, near);
        left_up = vu0_xy_const(0xBF800000, 0x3F800000);
        *put++ = vu0_join(left_up, near);
        right_down = vu0_xy_const(0x3F800000, 0xBF800000);
        *put++ = vu0_join(right_down, near);
        left_down = vu0_xy_const(0xBF800000, 0xBF800000);
        *put++ = vu0_join(left_down, near);
        far = vu0_z_const(0xBF800000);
        *put++ = vu0_join(right_up, far);
        *put++ = vu0_join(left_up, far);
        *put++ = vu0_join(right_down, far);
        *put++ = vu0_join(left_down, far);
        cube_face_corners_initialized = 1;
    }
    if (is_opposite(face, other)) {
        vu0_q *normals = cube_face_normals;
        s32 i;

        for (i = 0; i < 2; i++) {
            f32 one = 1.0f; /* FAKEMATCH: set in front of the lookups, so that the 1.0 leaves the loop before the vector of ones. */
            s32 between = cube_face_between_faces_table[face][i];
            f32 turn;
            s32 ahead, axis;

            corner = cube_face_shared_corner_table[face][between];
            offset.q = vu0_sub_xyz(from->q, cube_corner_positions[corner]);
            axis = cube_face_shared_axis_table[face][between];
            clear_lane(offset.f, axis);
            second = offset.q;
            second = unit_of(second, saved);
            way.f[i] = away_in(second, normals[face], saved);
            corner = cube_face_shared_corner_table[between][other];
            offset.q = vu0_sub_xyz(to->q, cube_corner_positions[corner]);
            axis = cube_face_shared_axis_table[between][other];
            clear_lane(offset.f, axis);
            second = offset.q;
            second = unit_of(second, saved);
            /* FAKEMATCH: the disc loads the unit vector into a general register and copies it (lq; qmtc2). GCC keeps that copy only when
             * there are two: gcse folds one, and with a single one the second cse pass reads the first name again. */
            third = second;
            unit = third;
            ahead = dot_at(&third, &normals[between], saved) >= 0.0f;
            turn = one - dot_at(&unit, &normals[other], saved);
            if (ahead) {
                way.f[i] = way.f[i] - turn;
            } else {
                way.f[i] = way.f[i] + turn;
            }
        }
        turned = way.f[1] < way.f[0] ? way.f[1] : way.f[0];
    } else {
        s32 axis;

        corner = cube_face_shared_corner_table[face][other];
        axis = cube_face_shared_axis_table[face][other];
        way.q = vu0_sub_xyz(cube_corner_positions[corner], from->q);
        offset.q = vu0_sub_xyz(to->q, cube_corner_positions[corner]);
        way.f[axis] = 0.0f;
        offset.f[axis] = 0.0f;
        turned = 1.0f - cosine(way.q, offset.q, saved);
    }
    return turned;
}
