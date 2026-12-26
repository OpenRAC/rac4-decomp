/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    s16 player;
    s16 vehicle;
    s32 f4;
    s32 amount;
    u8 fC;
    u8 fD;
    u8 fE;
    u8 padF[5];
    f32 speed;
    s32 f18[2];
    void *particles[8];
    vu0_q f40;
    vu0_q place;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[3];
    u16 mode_flags;
    u8 pad36[0x98 - 0x36];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[8];
    Moby *parent;
    u8 padBC[4];
    vu0_q basis[3];
    vu0_q angle;
};

extern Moby *repair_drone_leader_l01[1];
s32 D_L01_00220CF0[1] = {0};
s32 D_L01_00220CF4[1] = {0};
extern vu0_q repair_drone_orbit_points[8];
extern vu0_q repair_drone_orbit_axes[8];

extern void func_00474368(Moby *, s32, s32);

/* The three axes of a rotation given as three angles. */
static __inline__ void set_axes(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q x, y, z;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    x = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    y = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    z = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
    moby->basis[1] = y;
    moby->basis[2] = z;
    moby->basis[0] = x;
}

/* Stores a vector. */
static __inline__ void put(vu0_q *out, vu0_q v) {
    *out = v;
}

/* A direction with a given length. */
static __inline__ void put_resized(vu0_q *out, vu0_q v, f32 length) {
    *out = vu0_resize_own(v, length);
}

/* A direction with a given length, made from a copy. */
static __inline__ void put_resized_copy(vu0_q *out, vu0_q v, f32 length, s32 *acc) {
    vu0_q ones = vu0_ones();
    vu0_q r, sum;
    vu0_q saved[2];
    s32 bits, state;

    r = v;
    sum = vu0_sum_acc(vu0_mul(r, r), ones, *acc);
    vu0_resize_copy_begin(v, length, sum, r, sum, state);
    saved[0] = sum;
    bits = vu0_low_word(sum);
    if (bits) {
        vu0_wait_times_q(r, v, state);
    } else {
        r = vu0_clear_xyz(r);
    }
    *out = r;
}

/* The vector at right angles to two others. */
static __inline__ void put_cross(vu0_q *out, vu0_q a, const vu0_q *b, s32 *acc) {
    *out = vu0_cross_acc(*b, a, *b, *acc);
}

/* The point half a unit above a place, along the third of its axes. */
static __inline__ vu0_q above(const vu0_q *place, const vu0_q *m) {
    return vu0_add_xyz(*place, vu0_scale_xyz(m[2], vu0_lit_x(0.5f)));
}

/* Prepares a flying repair unit; the first one also sets up the eight directions of the particles and the axes they turn about. */
void repair_drone_init(Moby *moby) {
    Vars *vars = moby->vars;

    moby->mode_flags |= 0x41;
    moby->collision = 0;
    if (moby->parent != NULL) {
        moby->position = moby->parent->position;
        moby->angle = moby->parent->angle;
    }
    vars->place = above(&moby->position, moby->basis);
    vars->fC = 0;
    vars->f18[1] = 0;
    vars->player = -1;
    vars->fE = 0;
    vars->vehicle = -1;
    vars->f4 = -1;
    vars->f18[0] = 0;
    if (repair_drone_leader_l01[0] == NULL) {
        vu0_q front, side, up;
        s32 acc;
        const vu0_q *m;

        repair_drone_leader_l01[0] = moby;
        D_L01_00220CF0[0] = 0;
        D_L01_00220CF4[0] = 0;
        moby->f30 = 0xFF;
        set_axes(moby, (f32 *)&moby->angle);
        m = moby->basis;
        front = m[0];
        side = m[1];
        up = m[2];
        put_resized(&repair_drone_orbit_points[0], front, 0.25f);
        put(&repair_drone_orbit_axes[0], up);
        put_resized(&repair_drone_orbit_points[1], side, 0.25f);
        put(&repair_drone_orbit_axes[1], front);
        put_resized(&repair_drone_orbit_points[2], up, 0.25f);
        put(&repair_drone_orbit_axes[2], side);
        put_resized_copy(&repair_drone_orbit_points[3], vu0_add_xyz(front, up), 0.25f, &acc);
        put_cross(&repair_drone_orbit_axes[3], side, &repair_drone_orbit_points[3], &acc);
        put_resized_copy(&repair_drone_orbit_points[4], vu0_add_xyz(front, side), 0.25f, &acc);
        put_cross(&repair_drone_orbit_axes[4], up, &repair_drone_orbit_points[4], &acc);
        put_resized_copy(&repair_drone_orbit_points[5], vu0_sub_xyz(side, up), 0.25f, &acc);
        put_cross(&repair_drone_orbit_axes[5], front, &repair_drone_orbit_points[5], &acc);
        put_resized_copy(&repair_drone_orbit_points[6], vu0_sub_xyz(front, up), 0.25f, &acc);
        put_cross(&repair_drone_orbit_axes[6], side, &repair_drone_orbit_points[6], &acc);
        put_resized_copy(&repair_drone_orbit_points[7], vu0_sub_xyz(front, side), 0.25f, &acc);
        put_cross(&repair_drone_orbit_axes[7], up, &repair_drone_orbit_points[7], &acc);
    }
    func_00474368(moby, 1, -1);
}
