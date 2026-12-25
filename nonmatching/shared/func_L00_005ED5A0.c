/* Not matching yet: BYTES 176/1008 (55 words differ) (tools/try_func.py func_L00_005ED5A0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"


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
    u8 pad00[0x3C];
    s32 flags;
} Joint;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern Joint *func_00477FE0(Moby *);
extern void func_00476D60(vu0_q *, void *);


static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = vu0_axis_w();
}

/* The same basis from three angles already read. */
static __inline__ void euler_xyz(vu0_q *m, f32 x, f32 y, f32 z) {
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

#define TURN(v_, m_) __extension__({ vu0_q r_, x_ = (v_); \
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"((m_)[0]), "j"(x_)); \
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"((m_)[1]), "j"(x_)); \
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"((m_)[2]), "j"(x_)); \
    __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"((m_)[3]), "j"(x_)); r_; })

static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *m) {
    s32 acc;
    out[0] = TURN(a[0], m);
    out[1] = TURN(a[1], m);
    out[2] = TURN(a[2], m);
    out[3] = TURN(a[3], m);
}

/* Puts a point and three angles into the axes of an object's joint: the point goes out, the turn to a quaternion. */
s32 func_L00_005ED5A0(s32 unused, Moby *moby, vu0_q point, const f32 *angle, vu0_q *out, void *turn) {
    Joint *joint = func_00477FE0(moby);
    vu0_q inverse[4];

    if (joint == 0) {
        return 0;
    }
    if (joint->flags & 0x40) {
        inverse[3] = vu0_unit_r();
        euler_basis(inverse, moby->angle);
        vu0_transpose(inverse, inverse);
    } else {
        copy_rows(inverse, moby->basis);
        vu0_transpose(inverse, inverse);
    }
    {
        vu0_q local[1];

        local[0] = vu0_turn4(vu0_sub_xyz(point, moby->pos), inverse);
        *out = local[0];
    }
    {
        vu0_q m[4];

        euler_xyz(m, angle[0], angle[1], angle[2]);
        vu0_store_unit(&m[3]);

        multiply(m, m, inverse);
        func_00476D60(m, turn);
    }
    return 1;
}
