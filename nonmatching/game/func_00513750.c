/* Not matching yet: SIZE ours 824 / disc 804 (tools/try_func.py func_00513750 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf13 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    f32 angle[4];
} Part;

extern void func_00476D60(vu0_q *, f32 *);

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

#define store_axis(p) __asm__("sqc2 $vf0, %0" : "=m"(*(p)))

#define turn4(v, m, acc) \
    __extension__({ \
        vu0_q t_; \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"((m)[0]), "j"(v)); \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"((m)[1]), "j"(v)); \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"((m)[2]), "j"(v)); \
        __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(t_) : "l"(acc), "j"((m)[3]), "j"(v)); \
        t_; \
    })

#define turn_point(v, m, acc)                                                                      \
    __extension__({                                                                                \
        vu0_q r_[1];                                                                               \
        r_[0] = turn4(v, m, acc);                                                         \
        r_[0];                                                                                     \
    })
static __inline__ vu0_q turn_in(vu0_q v, const vu0_q *m) {
    vu0_q r[1];
    s32 acc;

    r[0] = turn4(v, m, acc);
    return r[0];
}
static __inline__ void turn_rows(vu0_q *out, const vu0_q *a, const vu0_q *m) {
    vu0_q x, y, z, w;
    s32 acc;

    x = turn4(a[0], m, acc);
    y = turn4(a[1], m, acc);
    z = turn4(a[2], m, acc);
    w = turn4(a[3], m, acc);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}

/* Turns a part by three angles about a point of its own that stays where it is. */
void func_00513750(Part *part, vu0_q offset, f32 x, f32 y, f32 z) {
    vu0_q m[4], r[4];
    vu0_q before, after;
    f32 turn[4];
    s32 acc;
    f32 *angle = part->angle;

    euler_basis(m, angle);
    store_axis(&m[3]);
    before = turn_point(offset, m, acc);
    turn[0] = x;
    turn[1] = y;
    turn[2] = z;
    euler_basis(r, turn);
    store_axis(&r[3]);
    {
        vu0_q x_, y_, z_, w_;

        x_ = turn4(r[0], m, acc);
        y_ = turn4(r[1], m, acc);
        z_ = turn4(r[2], m, acc);
        w_ = turn4(r[3], m, acc);
        m[0] = x_;
        m[1] = y_;
        m[2] = z_;
        m[3] = w_;
    }
    after = turn_point(offset, m, acc);
    part->position = vu0_add_xyz(part->position, vu0_sub_xyz(before, after));
    func_00476D60(m, part->angle);
}
