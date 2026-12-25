/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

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

typedef struct {
    u8 pad00[0xF0];
    f32 angle[4];
} Pose;

typedef struct {
    u8 pad00[0x2EF0];
    Pose *pose;
} Player;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;

extern f32 math_atan2(f32, f32);

/* Copies three rows of a matrix and makes the fourth the unit w axis. */
static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = vu0_axis_w();
}

/* Turns a direction into the player's own axes and gives its two angles: the slope and the heading. */
void hero_get_local_angles(Player *player, const vu0_q *direction, f32 *angles) {
    vu0_q m[4];
    vu0_q inverse[4];

    euler_basis(m, player->pose->angle);
    vu0_store_axis(&m[3]);
    copy_rows(inverse, m);
    vu0_transpose(inverse, inverse);
    {
        Vec local;

        *(vu0_q *)&local = vu0_turn4(*direction, inverse);
        angles[0] = math_atan2(sqrt_asm(local.x * local.x + local.z * local.z), local.y);
        angles[1] = -math_atan2(local.z, local.x);
    }
}
