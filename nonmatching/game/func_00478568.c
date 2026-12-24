/* Not matching yet: BYTES 39/896 (tools/try_func.py func_00478568 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"

register vu0_q vu0_vf0 __asm__("vf0");

typedef struct Joint {
    f32 angle[4];
    vu0_q offset;
    f32 turn[4];
    u8 pad30[0x3C - 0x30];
    s32 flags;
} Joint;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
} Moby;

typedef struct Matrix {
    vu0_q rows[4];
} Matrix;

extern Joint *func_00477FE0(Moby *);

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

static __inline__ vu0_q low_words(vu0_q hi, vu0_q lo) {
    vu0_q r;
    __asm__("pextlw %0, %1, %2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

static __inline__ vu0_q high_words(vu0_q hi, vu0_q lo) {
    vu0_q r;
    __asm__("pextuw %0, %1, %2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

static __inline__ vu0_q low_halves(vu0_q hi, vu0_q lo) {
    vu0_q r;
    __asm__("pcpyld %0, %1, %2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

static __inline__ vu0_q high_halves(vu0_q hi, vu0_q lo) {
    vu0_q r;
    __asm__("pcpyud %0, %2, %1" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

static __inline__ void transpose(vu0_q *out, const vu0_q *m) {
    vu0_q c[4];
    vu0_q a = low_words(m[3], m[2]);
    vu0_q b = low_words(m[1], m[0]);
    vu0_q c2 = high_words(m[3], m[2]);
    vu0_q d = high_words(m[1], m[0]);

    c[0] = m[0];
    c[1] = m[1];
    c[2] = m[2];
    c[3] = vu0_vf0;
    out[0] = low_halves(a, b);
    out[1] = high_halves(a, b);
    out[2] = low_halves(c2, d);
    out[3] = high_halves(c2, d);
}

/* Moves a point with an object's joint: by its offset and turn, about the object. Clears the result without a joint. */
s32 func_00478568(void *unused, Moby *moby, const vu0_q *point, vu0_q *out) {
    Joint *joint = func_00477FE0(moby);
    vu0_q m[4];
    vu0_q v;

    if (joint == 0) {
        *out = 0;
        return 0;
    }
    euler_basis(m, joint->angle);
    m[3] = vu0_vf0;
    v = vu0_add_xyz(*point, joint->offset);
    v = vu0_sub_xyz(v, moby->position);
    if (joint->flags & 2) {
        vu0_q local[4];

        euler_basis(local, joint->turn);
        local[3] = vu0_axis_w();
        transpose(local, local);
        v = vu0_turn_self(v, local);
        v = vu0_turn_self(v, moby->basis);
    } else {
        v = vu0_turn_self(v, m);
    }
    v = vu0_add_xyz(v, moby->position);
    *out = vu0_sub_xyz(v, *point);
    return 1;
}
