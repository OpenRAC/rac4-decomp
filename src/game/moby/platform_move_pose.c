/* cflags: -mvu0-use-vf0-vf11 */
#include "common.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
} Moby;

typedef struct {
    f32 angle[4];
    vu0_q offset;
    f32 tilt[3];
    u8 pad2C[0x3C - 0x2C];
    s32 flags;
} Frame;

extern Frame *moby_pvar_header_word08(Moby *);
extern void matrix_get_euler_angles(vu0_q *, vu0_q *);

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
    m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    m[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    m[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_values(vu0_q *m, f32 x, f32 y, f32 z) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(x, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(y, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(z, vf15);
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

static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    vu0_q w = vu0_axis_w();

    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = w;
}

static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    s32 acc;
    vu0_q x = b[0], y = b[1], z = b[2], w = b[3];
    vu0_q a0 = a[0], a1 = a[1], a2 = a[2], a3 = a[3];

    out[0] = vu0_turn4_row(a0, x, y, z, w, acc);
    out[1] = vu0_turn4_row(a1, x, y, z, w, acc);
    out[2] = vu0_turn4_row(a2, x, y, z, w, acc);
    out[3] = vu0_turn4_row(a3, x, y, z, w, acc);
}

static __inline__ void take_from(vu0_q *p, vu0_q v) {
    *p = vu0_sub_xyz(*p, v);
}

static __inline__ void add_to(vu0_q *p, vu0_q v) {
    *p = vu0_add_xyz(*p, v);
}

/* pos in the frame that the object carries; m gets the frame's rows. */
static __inline__ void move_point(vu0_q *out, vu0_q *m, const Frame *frame, const Moby *moby, vu0_q pos) {
    vu0_q p;

    euler_basis(m, frame->angle);
    vu0_store_unit(&m[3]);
    add_to(&pos, frame->offset);
    *out = pos;
    take_from(&pos, moby->pos);
    *out = pos;
    if (frame->flags & 2) {
        vu0_q inverse[4];
        vu0_q tilt[4];

        euler_basis(tilt, frame->tilt);
        vu0_store_unit(&tilt[3]);
        copy_rows(inverse, tilt);
        vu0_transpose(inverse, inverse);
        *out = vu0_turn(pos, inverse);
        *out = vu0_turn(*out, moby->basis);
    } else {
        p = pos;
        p = vu0_turn_self(p, m);
        *out = p;
    }
    pos = moby->pos;
    p = vu0_add_xyz(*out, pos);
    *out = p;
}

/* Moves a position and a set of angles by the carried frame of a moby (its offset and turn,
   about the moby). Without such a frame it copies them unchanged. Returns whether there was one. */
s32 platform_move_pose(s32 unused, Moby *carrier, vu0_q position, vu0_q *angle, vu0_q *out_position, vu0_q *out_angle) {
    Frame *frame = moby_pvar_header_word08(carrier);
    vu0_q m[4];

    if (frame == 0) {
        *out_position = position;
        *out_angle = *angle;
        return 0;
    }
    move_point(out_position, m, frame, carrier, position);
    {
        vu0_q turned[4];

        euler_values(turned, ((f32 *)angle)[0], ((f32 *)angle)[1], ((f32 *)angle)[2]);
        vu0_store_unit(&turned[3]);
        multiply(turned, turned, m);
        matrix_get_euler_angles(turned, out_angle);
    }
    return 1;
}
