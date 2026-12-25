/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct {
    u8 pad0000[0xB0];
    f32 angle[4];
    u8 pad00C0[0x2659 - 0xC0];
    u8 frame;
} Player;

extern f32 angle_add(f32, f32);
extern void matrix_get_euler_angles(vu0_q *, f32 *);

/* Makes the fourth row of a matrix the unit w axis. */
static __inline__ void set_axis(vu0_q *m) {
    vu0_store_unit(&m[3]);
}

/* A matrix row (x, y, z). */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Builds the three rows of a rotation matrix from three Euler angles. */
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

/* The product of two matrices. */
static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    s32 acc;
    vu0_q x = b[0];
    vu0_q y = b[1];
    vu0_q z = b[2];
    vu0_q w = b[3];
    vu0_q v0 = a[0];
    vu0_q v1 = a[1];
    vu0_q v2 = a[2];
    vu0_q v3 = a[3];

    out[0] = vu0_turn4_row(v0, x, y, z, w, acc);
    out[1] = vu0_turn4_row(v1, x, y, z, w, acc);
    out[2] = vu0_turn4_row(v2, x, y, z, w, acc);
    out[3] = vu0_turn4_row(v3, x, y, z, w, acc);
}

/* Turns the player by three angles; about the vertical alone, only its heading changes. */
void hero_rotate(Player *player, f32 angle_x, f32 angle_y, f32 angle_z) {
    if (angle_x == 0.0f && angle_y == 0.0f && player->frame != 1) {
        player->angle[2] = angle_add(player->angle[2], angle_z);
    } else {
        f32 delta[4];
        vu0_q a[4];
        vu0_q b[4];

        delta[0] = angle_x;
        delta[1] = angle_y;
        delta[2] = angle_z;
        euler_basis(a, delta);
        set_axis(a);
        euler_basis(b, player->angle);
        set_axis(b);
        multiply(b, a, b);
        matrix_get_euler_angles(b, player->angle);
    }
}
