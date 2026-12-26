/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

typedef struct Pulse {
    u8 pad0[8];
    f32 size;
    f32 phase;
} Pulse;

typedef struct Spark {
    u8 pad0[0x20];
    Pulse pulse;
} Spark;

typedef struct Vars {
    f32 pulse;
    f32 phase;
    s16 f8;
    f32 fC;
    vu0_q position;
    vu0_q direction;
    Spark *sparks[8];
    u8 pad50[2];
    u8 f52;
    s16 f54[4];
    u8 pad5C[4];
    f32 f60[4];
    s32 f70;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x31];
    u8 f67;
    u8 pad68[0x30];
    s32 collision;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[8];
    struct Moby *parent;
    u8 padBC[2];
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    union {
        vu0_q q;
        f32 f[4];
    } angle;
} Moby;

extern struct { Moby *p; } spark_glow_owner_moby;
extern s32 D_00223550;
extern vu0_q spark_glow_ring_offsets[];
extern vu0_q spark_glow_ring_axes[];
extern const f32 spark_glow_phase_steps[];
extern f32 math_sin(f32);
extern f32 angle_add_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern vu0_q gravity_move_point(vu0_q, vu0_q, f32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern s32 spark_glow_ring_spawn(Moby *, u8 *);
extern void spark_glow_ring_rotate_points(void);
extern void spark_glow_fly_to_player(Moby *);

/* The three axes of a turn by three angles. */
static __inline__ void euler_basis(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes, xy;

    lanes = vu0_c60_free_acc(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_c60_free_acc(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_c60_free_acc(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    xy = vu0_quad_floats(cy * cz, cy * sz);
    moby->basis[0] = vu0_join(xy, vu0_z_and_zero(-sy));
    xy = vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz);
    moby->basis[1] = vu0_join(xy, vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    moby->basis[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* A vector scaled to a length. */
static __inline__ vu0_q scaled(vu0_q v, f32 length, s32 *acc) {
    vu0_q r, scale, sum, saved[2];
    vu0_q ones = vu0_ones();
    s32 word = vu0_word(length), state;

    r = v;
    sum = vu0_sum_acc(vu0_square(r), ones, *acc);
    scale = vu0_word_x(word);
    vu0_rsqrt_by(scale, sum, state);
    saved[0] = sum;
    if (vu0_low_word(sum)) {
        r = vu0_times_q(v, state);
    } else {
        vu0_clear_done(r, state);
    }
    return r;
}

/* A vector scaled to a length. */
static __inline__ void set_length(vu0_q *out, vu0_q v, f32 length, s32 *acc) {
    *out = scaled(v, length, acc);
}

/* One vector into another. */
static __inline__ void copy(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Sets the flag of a state the first time it runs; 1 if it was not set. */
static __inline__ s32 first_run(Moby *moby) {
    s32 first = (moby->fBE ^ 1) & 1;

    if (first) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* The row behind m, scaled to a length. */
static __inline__ vu0_q row_after(const vu0_q *m, f32 length) {
    vu0_q weight = vu0_ones();
    vu0_q out, r, sum, saved[2];
    s32 q;

    vu0_resize_begin(&m[1], length, vu0_sum_lo_xyz(vu0_mul(out, out), weight), r, out, sum, q);
    saved[0] = sum;
    if (vu0_low_word(sum)) {
        vu0_resize_product(out, r, q);
    } else {
        out = vu0_clear_xyz(out);
    }
    return out;
}

/* The three rows of a basis. */
static __inline__ void rows_of(const vu0_q *m, vu0_q *x, vu0_q *y, vu0_q *z) {
    *x = m[0];
    *y = m[1];
    *z = m[2];
}

/* A vector scaled to a length, squared before it is copied. */
static __inline__ void set_resized(vu0_q *out, vu0_q v, f32 length) {
    *out = vu0_resize_at(&v, length);
}

/* The cross product of a vector and the one at in. */
static __inline__ void set_cross(vu0_q *out, vu0_q a, const vu0_q *in, s32 *acc) {
    vu0_q b = *in;

    vu0_cross_onto_acc(b, a, *acc);
    *out = b;
}

/* Updates a glow that follows its parent and wears eight sparks: 0 sets it up (the first one makes the shared
 * directions and axes), 1 and 2 follow the parent and pulse the sparks, 3 ends it, 4 waits. */
void spark_glow_update(Moby *moby) {
    Vars *vars = moby->vars;
    f32 zero, yaw, spin_angle;
    vu0_q up_offset;
    s32 i, j, k;
    s32 acc;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        moby->flags |= 0x41;
        moby->collision = 0;
        moby->f67 = 0;
        moby->position = moby->parent->position;
        moby->angle.q = moby->parent->angle.q;
        euler_basis(moby, moby->angle.f);
        vars->position = row_after(&moby->basis[1], 0.5f);
        vars->position = vu0_add_xyz(vars->position, moby->position);
        *(s32 *)&vars->pulse = 0;
        vars->f8 = 0;
        zero = vars->pulse;
        vars->phase = rand_range_pal(zero, 3.1415927f);
        vars->fC = zero;
        vars->f52 = 0;
        for (i = 0; i < 4; i++) {
            vars->f60[i] = rand_below_pal(0xFF);
            vars->f54[i] = 75;
        }
        for (j = 7; j >= 0; j--) {
            vars->sparks[j] = 0;
        }
        if (spark_glow_owner_moby.p == 0) {
            vu0_q x, y, z;

            euler_basis(moby, moby->angle.f);
            spark_glow_owner_moby.p = moby;
            moby->f30 = 0xFF;
            rows_of(moby->basis, &x, &y, &z);
            set_resized(&spark_glow_ring_offsets[0], x, 0.25f);
            copy(&spark_glow_ring_axes[0], z);
            set_resized(&spark_glow_ring_offsets[1], y, 0.25f);
            copy(&spark_glow_ring_axes[1], x);
            set_resized(&spark_glow_ring_offsets[2], z, 0.25f);
            copy(&spark_glow_ring_axes[2], y);
            set_length(&spark_glow_ring_offsets[3], vu0_add_xyz(x, z), 0.25f, &acc);
            set_cross(&spark_glow_ring_axes[3], y, &spark_glow_ring_offsets[3], &acc);
            set_length(&spark_glow_ring_offsets[4], vu0_add_xyz(x, y), 0.25f, &acc);
            set_cross(&spark_glow_ring_axes[4], z, &spark_glow_ring_offsets[4], &acc);
            set_length(&spark_glow_ring_offsets[5], vu0_sub_xyz(y, z), 0.25f, &acc);
            set_cross(&spark_glow_ring_axes[5], x, &spark_glow_ring_offsets[5], &acc);
            set_length(&spark_glow_ring_offsets[6], vu0_sub_xyz(x, z), 0.25f, &acc);
            set_cross(&spark_glow_ring_axes[6], y, &spark_glow_ring_offsets[6], &acc);
            set_length(&spark_glow_ring_offsets[7], vu0_sub_xyz(x, y), 0.25f, &acc);
            set_cross(&spark_glow_ring_axes[7], z, &spark_glow_ring_offsets[7], &acc);
        }
        yaw = rand_range_pal(0.0f, 6.2831855f);
        vars->direction = vector_from_angles_pal(&D_00223550, 1.0f, yaw, rand_range_pal(-1.5707964f, 1.5707964f));
        spin_angle = rand_range_signed_pal(0.785398f, 1.5707964f);
        vars->direction = vu0_set_w(vars->direction, vu0_w_float(spin_angle));
    case 1:
        moby->position = moby->parent->position;
        vars->position = moby->parent->position;
        vars->position = gravity_move_point(moby->position, vars->position, -0.5f);
        moby->state = 2;
    case 2:
        vars->position = moby->position;
        up_offset = vu0_resize_own(moby->basis[2], 0.5f);
        vars->position = vu0_add_xyz(vars->position, up_offset);
        for (k = 0; k < 8; k++) {
            Spark *spark = vars->sparks[k];
            if (spark != 0) {
                Pulse *pulse = &spark->pulse;
                pulse->size = math_sin(pulse->phase) * 0.15f + 0.25f;
                pulse->phase = angle_add_pal(pulse->phase, spark_glow_phase_steps[k]);
            }
        }
        vars->pulse = math_sin(vars->phase) * 0.06f;
        vars->phase = angle_add_pal(vars->phase, 0.034906585f);
        if (spark_glow_owner_moby.p == moby) {
            spark_glow_ring_rotate_points();
        }
        spark_glow_ring_spawn(moby, 0);
        break;
    case 3:
        if (first_run(moby)) {
            vars->f70 = 0;
        }
        spark_glow_fly_to_player(moby);
        break;
    case 4:
        if (spark_glow_owner_moby.p == moby) {
            spark_glow_ring_rotate_points();
        }
        break;
    }
}
