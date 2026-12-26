/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x20];
    s32 (*f20)(s32, f32 *);
    u8 pad24[0x40 - 0x24];
    vu0_q *(*get_velocity)(s32);
} VehicleOps;

typedef union {
    vu0_q q;
    vu0_f4 v;
} Point;

typedef struct {
    u8 pad000[0x34];
    f32 f34;
    u8 pad038[0x4C - 0x38];
    VehicleOps *vehicle_ops;
    u8 pad050[0x68 - 0x50];
    f32 f68[4];
    u8 pad078[0x1E0 - 0x78];
    vu0_f4 f1E0[4];
    u8 pad220[0x270 - 0x220];
    vu0_q f270[4];
    u8 foot_planted[4];
    u8 pad2B4[0x2C4 - 0x2B4];
    s8 f2C4[4];
    u8 pad2C8[0x3F0 - 0x2C8];
    f32 pitch_velocity;
    f32 roll_velocity;
    f32 f3F8;
} Vehicle;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xB8 - 0x21];
    s32 parent;
    u8 padBC[0xC0 - 0xBC];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern f32 angle_add(f32, f32);
extern vu0_q walker_tilt_center;
vu0_q *walker_tilt_center_ptr = &walker_tilt_center;

/* A vector (x, y, z) built from three floats. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Builds a three-row rotation basis from three angles about x, y and z. */
static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = make_row(cy * cz, cy * sz, -sy);
    part->basis[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    part->basis[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* The smaller of two floats. */
static __inline__ f32 min_f(f32 a, f32 b) {
    return b < a ? b : a;
}

/* The larger of two floats. */
static __inline__ f32 max_f(f32 a, f32 b) {
    return a < b ? b : a;
}

static __inline__ f32 clamp(f32 v, f32 high, f32 low) {
    return max_f(min_f(v, high), low);
}

/* The scalar product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Adds to the x lane of a vector in memory. */
static __inline__ void add_x(vu0_q *v, f32 x) {
    *v = vu0_add_x(*v, vu0_float_x(x));
}

/* Adds to the y lane of a vector in memory. */
static __inline__ void add_y(vu0_q *v, f32 y) {
    *v = vu0_add_y(*v, vu0_float_x(y));
}

/* Adds the projections of a direction on the first two rows of a basis to x and y of a force. */
static __inline__ void push(vu0_q *force, const vu0_q *m, vu0_q dir) {
    add_x(force, dot(m[0], dir));
    add_y(force, dot(m[1], dir));
}

/* Scales a vector in memory. */
static __inline__ void scale_by(vu0_q *v, f32 k) {
    *v = vu0_scale_xyz(*v, vu0_float_x(k));
}

/* Rocks a floating walker: adds up the push at its four corners, turns it into a pitch and a
   roll speed, limits both angles to 30 degrees and rebuilds the basis. */
void walker_tilt_update(Moby *moby, Vehicle *vars) {
    vu0_q force[4];
    vu0_q torque[1];
    vu0_q *velocity;
    VehicleOps *ops;
    f32 speed;
    s32 i, n;
    vu0_q sum, clear;

    for (n = 3; n != -1; n--)
        ;
    ops = vars->vehicle_ops;
    velocity = ops->get_velocity(moby->parent);
    if (moby->state == 3) {
        speed = __builtin_fabsf(((f32 *)velocity)[2]) / vars->f34;
        speed = min_f(speed, 1.0f);
    }
    for (i = 0; i < 4; i++) {
        clear = vu0_zero();
        sum = vu0_copy(clear);
        force[i] = sum;
        if (moby->state == 3) {
            vu0_q dir = *velocity;
            f32 scale;

            dir = vu0_set_z(dir, vu0_lit_x(0.0f));
            if (vec_z(*velocity) > 0.0f) {
                scale = speed * -0.01f;
                scale *= speed;
                scale *= speed;
                scale_by(&dir, scale);
            } else {
                scale = speed * 0.01f;
                scale_by(&dir, scale);
            }
            push(&force[i], moby->basis, dir);
        } else if (vars->foot_planted[i]) {
            vu0_q corner, point;
            f32 ground, lift;

            corner = *(vu0_q *)&vars->f1E0[i];
            ground = vu0_lane_z(*(vu0_q *)&vars->f270[i]);
            point = vu0_turn_point(corner, moby->basis, moby->position);
            lift = (1.0f - max_f(min_f((vec_z(point) - ground) * 0.5f, 1.0f), 0.0f)) * 0.004f;
            force[i] = vu0_add_z(sum, vu0_float_x(clamp(lift, 0.1f, -0.1f)));
        } else if (vars->f2C4[i] >= 0) {
            f32 depth = vars->f68[i];

            if (depth < 0.0f) {
                clear = vu0_add_z(clear, vu0_float_x(clamp(-(depth * 0.01f), 0.1f, -0.1f)));
                force[i] = clear;
            }
        }
    }
    vars->pitch_velocity -= vars->pitch_velocity * 0.7f;
    if (__builtin_fabsf(vars->pitch_velocity) < 0.00043633234f) {
        vars->pitch_velocity = 0.0f;
    }
    vars->roll_velocity -= vars->roll_velocity * 0.7f;
    if (__builtin_fabsf(vars->roll_velocity) < 0.00043633234f) {
        vars->roll_velocity = 0.0f;
    }
    vars->pitch_velocity -= moby->angle[0] * 0.022f;
    vars->roll_velocity -= moby->angle[1] * 0.022f;
    for (i = 0; i < 4; i++) {
        vu0_q arm = vu0_sub_xyz(*(vu0_q *)&vars->f1E0[i], *walker_tilt_center_ptr);

        torque[0] = vu0_cross_xyz(force[i], arm, force[i]);
        vars->pitch_velocity = angle_add(vars->pitch_velocity, ((f32 *)torque)[0]);
        vars->roll_velocity = angle_add(vars->roll_velocity, ((f32 *)torque)[1]);
        vars->f3F8 = angle_add(vars->f3F8, ((f32 *)torque)[2]);
    }
    {
        vu0_q kick[1];

        if (ops->f20(moby->parent, (f32 *)kick)) {
            vars->pitch_velocity = angle_add(vars->pitch_velocity, ((f32 *)kick)[0]);
            vars->roll_velocity = angle_add(vars->roll_velocity, ((f32 *)kick)[1]);
        }
    }
    moby->angle[0] = angle_add(moby->angle[0], vars->pitch_velocity);
    moby->angle[1] = angle_add(moby->angle[1], vars->roll_velocity);
    moby->angle[0] = clamp(moby->angle[0], 0.5235988f, -0.5235988f);
    moby->angle[1] = clamp(moby->angle[1], 0.5235988f, -0.5235988f);
    euler_basis(moby, moby->angle);
}
