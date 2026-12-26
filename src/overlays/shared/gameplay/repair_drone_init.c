/* cflags: @divpad -mvu0-use-vf0-vf9 -fno-cse-skip-blocks */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s16 f00;
    s16 f02;
    s32 f04;
    u8 pad08[4];
    u8 f0C;
    u8 pad0D;
    u8 f0E;
    u8 pad0F[9];
    s32 f18;
    s32 f1C;
    u8 pad20[0x30];
    vu0_q centre;
} RepairDronePvars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x10];
    u8 update_dist;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x98 - 0x36];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    RepairDronePvars *vars;
    u8 padB0[8];
    struct Moby *owner;
    u8 padBC[4];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern void moby_set_state(void *, s32, s32);
typedef struct {
    Moby *value;
} FirstShield;

extern FirstShield repair_drone_leader;
s32 repair_promised_hero_health = 0;
s32 repair_promised_vehicle_health = 0;

extern vu0_q repair_drone_orbit_points[8];
extern vu0_q repair_drone_orbit_axes[8];

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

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

/* The third row of a matrix at half length. */
static __inline__ vu0_q half_up(const vu0_q *rows) {
    return vu0_scale_xyz(rows[2], vu0_const_x(0x3F000000));
}

/* Stores a vector scaled to a length; acc is the variable for the accumulator, one for all of them. */
#define set_length(dir, vector, length) { \
    vu0_q *out = (dir); \
    vu0_q v = (vector), weight = vu0_ones(), r, sum, scale; \
    vu0_q saved[2]; \
    s32 word, bits, state; \
    word = vu0_word(length); \
    __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word)); \
    r = v; \
    sum = vu0_sum_by(vu0_square(r), weight, &acc); \
    vu0_rsqrt_by(scale, sum, state); \
    saved[0] = sum; \
    bits = vu0_low_word(sum); \
    if (bits) { \
        r = vu0_times_q(v, state); \
    } else { \
        vu0_clear_done(r, state); \
    } \
    *out = r; \
}

/* Stores the axis at right angles to a direction and a row of the matrix. */
#define right_angle(axis, dir, row) { \
    const vu0_q *from = (dir); \
    vu0_q *out = (axis); \
    *out = vu0_cross_acc(*from, row, *from, acc); \
}

static __inline__ void set_axis(vu0_q *axis, vu0_q v) {
    *axis = v;
}

/* A direction at a given length. */
static __inline__ void set_dir(vu0_q *dir, const vu0_q *v, f32 length) {
    *dir = vu0_resize_at(v, length);
}

/* Sets up a repair drone: takes its owner's place and turn, and the first one also builds the
   eight orbit directions at a quarter length with their rotation axes. */
/* Sets up a shield: takes its owner's place and turn, and for the first one makes the eight directions round it
 * at a quarter length and the axis that goes with each.
 * FAKEMATCH: the lengths of the directions y - z and x - z are variables set in an earlier basic block. The compiler
 * (update_equiv_regs) puts a constant that is set and used once back in front of its use, but only after the first
 * scheduling pass, which on the disc does not see those two loads. */
void repair_drone_init(Moby *moby) {
    RepairDronePvars *vars;
    f32 y_z_length = 0.25f;
    f32 x_z_length;

    moby->collision = 0;
    vars = moby->vars;
    moby->flags |= 0x41;
    if (moby->owner != 0) {
        moby->position = moby->owner->position;
        *(vu0_q *)moby->angle = *(vu0_q *)moby->owner->angle;
    }
    vars->centre = vu0_add_xyz(moby->position, half_up(moby->basis));
    vars->f0C = 0;
    vars->f1C = 0;
    vars->f00 = -1;
    vars->f0E = 0;
    vars->f02 = -1;
    vars->f04 = -1;
    vars->f18 = 0;

    if (repair_drone_leader.value == 0) {
        repair_drone_leader.value = moby;
        repair_promised_hero_health = 0;
        repair_promised_vehicle_health = 0;
        moby->update_dist = 0xFF;
        euler_basis(moby, moby->angle);
        {
            s32 acc;
            const vu0_q *rows = moby->basis;
            vu0_q x = rows[0], y = rows[1], z = rows[2];

            set_dir(&repair_drone_orbit_points[0], &x, 0.25f);
            set_axis(&repair_drone_orbit_axes[0], z);
            set_dir(&repair_drone_orbit_points[1], &y, 0.25f);
            set_axis(&repair_drone_orbit_axes[1], x);
            set_dir(&repair_drone_orbit_points[2], &z, 0.25f);
            set_axis(&repair_drone_orbit_axes[2], y);
            set_length(&repair_drone_orbit_points[3], vu0_add_xyz(x, z), 0.25f);
            right_angle(&repair_drone_orbit_axes[3], &repair_drone_orbit_points[3], y);
            set_length(&repair_drone_orbit_points[4], vu0_add_xyz(x, y), 0.25f);
            right_angle(&repair_drone_orbit_axes[4], &repair_drone_orbit_points[4], z);
            x_z_length = 0.25f;
            set_length(&repair_drone_orbit_points[5], vu0_sub_xyz(y, z), y_z_length);
            right_angle(&repair_drone_orbit_axes[5], &repair_drone_orbit_points[5], x);
            set_length(&repair_drone_orbit_points[6], vu0_sub_xyz(x, z), x_z_length);
            right_angle(&repair_drone_orbit_axes[6], &repair_drone_orbit_points[6], y);
            set_length(&repair_drone_orbit_points[7], vu0_sub_xyz(x, y), 0.25f);
            right_angle(&repair_drone_orbit_axes[7], &repair_drone_orbit_points[7], z);
        }
    }
    moby_set_state(moby, 1, -1);
}
