/* Not matching yet: SIZE ours 1188 / disc 1208 (tools/try_func.py func_L00_005929A8 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

extern vu0_q D_003E4D90[8];
extern s32 D_004C24E0[6][6];
extern s32 D_004C2570[6][6];
extern s32 D_004C2600[6][2];
s32 D_00223380 = 0;
vu0_q *D_00222010 = 0;

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ void set_direction(vu0_q *out, vu0_q v) {
    vu0_q *unit = out;

    *unit = v;
    vu0_normalize(unit);
}

static __inline__ s32 is_opposite(s32 face, s32 other) {
    return abs(face - other) == 1;
}

static __inline__ f32 cosine(vu0_q a, vu0_q b) {
    vu0_q first, second;

    set_direction(&first, a);
    set_direction(&second, b);
    return dot(first, second);
}

/* How far two points on the faces of a cube are turned from each other, as one minus a cosine. Points on faces that
 * share an edge are measured in one step at the corner between them; points on opposite faces go over either of the two
 * faces between, and the shorter way counts. */
f32 func_L00_005929A8(Vec *from, Vec *to, s32 unused, s32 face, s32 other) {
    f32 turned = 0.0f;
    s32 corner;

    if (D_00223380 == 0) {
        vu0_q *put = D_003E4D90;
        vu0_q near, far, right_up, left_up, right_down, left_down;

        near = vu0_z_const(0x3F800000);
        right_up = vu0_pair_const_q(0x3F800000, 0x3F800000);
        *put++ = vu0_join(right_up, near);
        left_up = vu0_pair_const_q(0xBF800000, 0x3F800000);
        *put++ = vu0_join(left_up, near);
        right_down = vu0_pair_const_q(0x3F800000, 0xBF800000);
        *put++ = vu0_join(right_down, near);
        left_down = vu0_pair_const_q(0xBF800000, 0xBF800000);
        *put++ = vu0_join(left_down, near);
        far = vu0_z_const(0xBF800000);
        *put++ = vu0_join(right_up, far);
        *put++ = vu0_join(left_up, far);
        *put++ = vu0_join(right_down, far);
        *put++ = vu0_join(left_down, far);
        D_00223380 = 1;
    }
    if (is_opposite(face, other)) {
        Vec way;
        vu0_q *normals = D_00222010;
        s32 i;

        for (i = 0; i < 2; i++) {
            Vec offset;
            vu0_q first, second;
            s32 between = D_004C2600[face][i];
            f32 turn;
            s32 ahead, axis;
            f32 *lane;

            corner = D_004C2570[face][between];
            axis = D_004C24E0[face][between];
            offset.q = vu0_sub_xyz(from->q, D_003E4D90[corner]);
            lane = &offset.f[axis];
            *lane = 0.0f;
            set_direction(&first, offset.q);
            way.f[i] = 1.0f - dot(first, normals[face]);
            corner = D_004C2570[between][other];
            axis = D_004C24E0[between][other];
            offset.q = vu0_sub_xyz(to->q, D_003E4D90[corner]);
            lane = &offset.f[axis];
            *lane = 0.0f;
            set_direction(&second, offset.q);
            ahead = dot(second, normals[between]) >= 0.0f;
            turn = 1.0f - dot(second, normals[other]);
            if (ahead) {
                way.f[i] = way.f[i] - turn;
            } else {
                way.f[i] = way.f[i] + turn;
            }
        }
        turned = way.f[0] > way.f[1] ? way.f[1] : way.f[0];
    } else {
        Vec first, second;
        s32 axis;

        corner = D_004C2570[face][other];
        axis = D_004C24E0[face][other];
        first.q = vu0_sub_xyz(D_003E4D90[corner], from->q);
        second.q = vu0_sub_xyz(to->q, D_003E4D90[corner]);
        first.f[axis] = 0.0f;
        second.f[axis] = 0.0f;
        turned = 1.0f - cosine(first.q, second.q);
    }
    return turned;
}
