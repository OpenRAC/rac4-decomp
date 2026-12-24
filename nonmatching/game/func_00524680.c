/* Not matching yet: SIZE ours 436 / disc 440 (tools/try_func.py func_00524680 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xF0];
    f32 angle[4];
} Moby;

typedef struct {
    u8 pad0000[0x2659];
    u8 frame;
    u8 pad265A[0x2EF0 - 0x265A];
    Moby *moby;
} Player;

static __inline__ void set_axis(vu0_q *m) {
    vu0_store_axis(&m[3]);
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

static __inline__ void add_turned(vu0_q *out, const vu0_q *in, vu0_q v, const vu0_q *m) {
    vu0_q turned[1];
    turned[0] = vu0_turn4(v, m);
    *out = vu0_add_xyz(*in, turned[0]);
}

/* Moves a point up by a height: along the world's third axis, or along the player's own. */
void func_00524680(Player *player, vu0_q *out, vu0_q *in, f32 height) {
    switch (player->frame) {
    case 0:
        *out = *in;
        *out = vu0_add_z(*out, vu0_float_x(height));
        break;
    case 1:
    case 2: {
        vu0_q m[4];
        vu0_q offset = vu0_set_z(vu0_zero(), vu0_float_x(height));

        euler_basis(m, player->moby->angle);
        set_axis(m);
        add_turned(out, in, offset, m);
        break;
    }
    }
}
