/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

/* One matrix row (x, y, z, 0) from three floats. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The three rows of the rotation made by the three angles. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q a, b, c;

    a = vu0_call_c60(angle[0], vf15);
    b = vu0_call_c60(angle[1], vf15);
    c = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(a);
    sc[1] = vec_x(__builtin_prot3w(a));
    sx = sc[0];
    cx = sc[1];
    sc[0] = vec_x(b);
    sc[1] = vec_x(__builtin_prot3w(b));
    sy = sc[0];
    cy = sc[1];
    sc[0] = vec_x(c);
    sc[1] = vec_x(__builtin_prot3w(c));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q rows[3];
} Obj;

extern void func_0046C880(void *, s32, vu0_q *);
extern void func_004706F0(Obj *);

/* Places an object at an offset from another object's joint and turns it by a set of angles in that joint's frame. */
void func_L14_003E8F98(void *source, Obj *obj, s32 joint, vu0_q offset, const vu0_q *angles) {
    vu0_q turn[1];
    vu0_q m[4];
    vu0_q rot[3];
    s32 acc;

    turn[0] = *angles;
    euler_basis(rot, (const f32 *)turn);
    func_0046C880(source, joint, m);
    {
        vu0_q origin = m[3];
        offset = vu0_turn4_row(offset, m[0], m[1], m[2], origin, acc);
        obj->position = vu0_add_xyz(offset, origin);
    }
    obj->rows[0] = vu0_turn_row(rot[0], m[0], m[1], m[2], acc);
    {
        vu0_q *rows = obj->rows;
        rows[1] = vu0_turn_row(rot[1], m[0], m[1], m[2], acc);
        rows[2] = vu0_turn_row(rot[2], m[0], m[1], m[2], acc);
    }
    func_004706F0(obj);
}
