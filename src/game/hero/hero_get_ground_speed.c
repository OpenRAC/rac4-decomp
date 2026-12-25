/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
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
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}


typedef struct {
    u8 pad00[0xF0];
    f32 angle[4];
} Pose;

typedef struct {
    u8 pad00[0x2659];
    u8 gravity_mode;
    u8 pad265A[0x2EF0 - 0x265A];
    Pose *pose;
} Player;

static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = vu0_unit_r();
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q local[1];

    local[0] = vu0_turn4(v, m);
    return local[0];
}

/* Gives the speed over the player's ground plane, or 0 in a mode without one. */
f32 hero_get_ground_speed(Player *player, const vu0_q *velocity) {
    switch (player->gravity_mode) {
    case 0:
        return length_xy(*velocity);
    case 1:
    case 2: {
        vu0_q m[4];
        vu0_q inverse[4];

        euler_basis(m, player->pose->angle);
        vu0_store_axis(&m[3]);
        copy_rows(inverse, m);
        vu0_transpose(inverse, inverse);
        return length_xy(turned(*velocity, inverse));
    }
    }
    return 0.0f;
}
