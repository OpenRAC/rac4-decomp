/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0000[0xB0];
    f32 angle[4];
    u8 pad00C0[0x2659 - 0xC0];
    u8 frame;
} Player;

extern f32 func_00453B10(f32, f32);
extern void func_00476D60(vu0_q *, f32 *);

static __inline__ void set_axis(vu0_q *m) {
    vu0_store_unit(&m[3]);
}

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
void func_0051B730(Player *player, f32 x, f32 y, f32 z) {
    if (x == 0.0f && y == 0.0f && player->frame != 1) {
        player->angle[2] = func_00453B10(player->angle[2], z);
    } else {
        f32 turn[4];
        vu0_q a[4];
        vu0_q b[4];

        turn[0] = x;
        turn[1] = y;
        turn[2] = z;
        euler_basis(a, turn);
        set_axis(a);
        euler_basis(b, player->angle);
        set_axis(b);
        multiply(b, a, b);
        func_00476D60(b, player->angle);
    }
}
