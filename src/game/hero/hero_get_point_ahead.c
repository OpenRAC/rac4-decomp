/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0xF0];
    f32 rot[3];
} Body;

typedef struct {
    u8 pad0000[0x2659];
    u8 gravity_mode;
    u8 pad265A[0x2EF0 - 0x265A];
    Body *body;
} Hero;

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


/* The point `length` ahead on a heading: (cos, sin) in xy, without z and w. */
static __inline__ vu0_q flat_ahead(f32 angle, f32 length) {
    f32 sc[2];
    s32 vf15;

    vu0_sin_cos(angle, sc, vf15);
    return pcpyld_asm(0, vu0_quad_xy(sc[1] * length, sc[0] * length));
}

/* The same as an xy pair. */
static __inline__ vu0_q ahead(f32 angle, f32 length) {
    f32 sc[2];
    s32 vf15;

    vu0_sin_cos(angle, sc, vf15);
    return vu0_quad_floats(sc[1] * length, sc[0] * length);
}

static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q local[1];

    local[0] = vu0_turn4(v, m);
    return local[0];
}

/* Gives the point `length` ahead of `from` in the direction the hero faces: flat in state 0, turned by all three
   angles in states 1 and 2. The offset's w is read before it is set, as on the disc: only its w is left. */
void hero_get_point_ahead(Hero *hero, vu0_q *out, vu0_q *from, f32 length) {
    switch (hero->gravity_mode) {
    case 0:
        *out = *from;
        *out = vu0_add_xy(*out, flat_ahead(hero->body->rot[2], length));
        break;
    case 1:
    case 2: {
        vu0_q offset;
        vu0_q m[4];
        vu0_q start = *from;

        offset = vu0_set_xyz(offset, vu0_join(ahead(0.0f, length), vu0_pair_const(0, 0)));
        euler_basis(m, hero->body->rot);
        vu0_store_unit(&m[3]);
        offset = turned(offset, m);
        *out = vu0_add_xyz(start, offset);
        break;
    }
    }
}
