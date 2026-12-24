/* Not matching yet: SIZE ours 6032 / disc 6040 (tools/try_func.py func_L01_0048C618 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 -G16 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u, v;
} Uv;

typedef struct {
    u8 pad00[0x23];
    u8 alpha;
    u8 pad24[0xD];
    u8 visible;
} Owner;

typedef struct {
    u8 pad000[0x170];
    Owner *owner;
    u8 pad174[0x44];
    f32 f1B8;
    u8 pad1BC[0xBD8];
    f32 fD94;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    vu0_q *pos;
    u32 *col;
    Uv *uv;
} Buf;

extern Buf D_00222B10;
extern s32 D_0021DDB8;
vu0_q *D_00221BA0 = 0;

extern void func_0046C880(void *, s32, vu0_q *);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);

static __inline__ f32 fmax_asm(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* Two constant float words, the low one loaded first. */
#define XY(x, y)                                                                             \
    __extension__({                                                                          \
        u64 pair_;                                                                           \
        vu0_q lo_, hi_;                                                                      \
        __asm__("li %1, %3\n\tli %2, %4\n\tpextlw %0, %2, %1"                            \
                : "=r"(pair_), "=r"(lo_), "=r"(hi_) : "i"(x), "i"(y));                        \
        pair_;                                                                               \
    })
#define V(n, x, y, z) D_00222B10.pos[n] = vu0_pack(XY(x, y), vu0_zw_const(z));
#define VERTS_0 \
    V(0, 0xBF800000, 0xC0266666, 0x3FB33333) \
    V(1, 0xC1200000, 0xC0266666, 0x3FB33333) \
    V(2, 0xBF800000, 0x40000000, 0x3FB33333) \
    V(3, 0xC1200000, 0x40000000, 0x3FB33333) \
    V(4, 0xBF800000, 0x40000000, 0x3FB33333) \
    V(5, 0xC1200000, 0x40000000, 0x3FB33333) \
    V(6, 0xBF800000, 0x3F666666, 0xC0400000) \
    V(7, 0xC1200000, 0x3F666666, 0xC0400000) \
    V(8, 0xBF800000, 0x3F666666, 0xC0400000) \
    V(9, 0xC1200000, 0x3F666666, 0xC0400000) \
    V(10, 0xBF800000, 0xC0266666, 0x3FB33333) \
    V(11, 0xC1200000, 0xC0266666, 0x3FB33333)
#define VERTS_1 \
    V(0, 0xBF800000, 0x40266666, 0x3FB33333) \
    V(1, 0xC1200000, 0x40266666, 0x3FB33333) \
    V(2, 0xBF800000, 0xC0000000, 0x3FB33333) \
    V(3, 0xC1200000, 0xC0000000, 0x3FB33333) \
    V(4, 0xBF800000, 0xC0000000, 0x3FB33333) \
    V(5, 0xC1200000, 0xC0000000, 0x3FB33333) \
    V(6, 0xBF800000, 0xBF666666, 0xC0400000) \
    V(7, 0xC1200000, 0xBF666666, 0xC0400000) \
    V(8, 0xBF800000, 0xBF666666, 0xC0400000) \
    V(9, 0xC1200000, 0xBF666666, 0xC0400000) \
    V(10, 0xBF800000, 0x40266666, 0x3FB33333) \
    V(11, 0xC1200000, 0x40266666, 0x3FB33333)
#define VERTS_2 \
    V(0, 0x00000000, 0xC1000000, 0xBFE66666) \
    V(1, 0xC1100000, 0xC1000000, 0xBFE66666) \
    V(2, 0x00000000, 0xC0D9999A, 0xC0C33333) \
    V(3, 0xC1100000, 0xC0D9999A, 0xC0C33333) \
    V(4, 0x00000000, 0xC0D9999A, 0xC0C33333) \
    V(5, 0xC1100000, 0xC0D9999A, 0xC0C33333) \
    V(6, 0x00000000, 0x40D9999A, 0xC0C33333) \
    V(7, 0xC1100000, 0x40D9999A, 0xC0C33333) \
    V(8, 0x00000000, 0x40D9999A, 0xC0C33333) \
    V(9, 0xC1100000, 0x40D9999A, 0xC0C33333) \
    V(10, 0x00000000, 0x41000000, 0xBFE66666) \
    V(11, 0xC1100000, 0x41000000, 0xBFE66666) \
    V(12, 0x00000000, 0x41000000, 0xBFE66666) \
    V(13, 0xC1100000, 0x41000000, 0xBFE66666) \
    V(14, 0x00000000, 0x40466666, 0x40A66666) \
    V(15, 0xC1100000, 0x40466666, 0x40A66666) \
    V(16, 0x00000000, 0x40466666, 0x40A66666) \
    V(17, 0xC1100000, 0x40466666, 0x40A66666) \
    V(18, 0x00000000, 0xC0466666, 0x40A66666) \
    V(19, 0xC1100000, 0xC0466666, 0x40A66666) \
    V(20, 0x00000000, 0xC0466666, 0x40A66666) \
    V(21, 0xC1100000, 0xC0466666, 0x40A66666) \
    V(22, 0x00000000, 0xC1000000, 0xBFE66666) \
    V(23, 0xC1100000, 0xC1000000, 0xBFE66666)
#define VERTS_3 \
    V(0, 0x00000000, 0xC1000000, 0xBFE66666) \
    V(1, 0xC1300000, 0xC1000000, 0xBFE66666) \
    V(2, 0x00000000, 0xC0D9999A, 0xC0C33333) \
    V(3, 0xC1300000, 0xC0D9999A, 0xC0C33333) \
    V(4, 0x00000000, 0xC0D9999A, 0xC0C33333) \
    V(5, 0xC1300000, 0xC0D9999A, 0xC0C33333) \
    V(6, 0x00000000, 0x40D9999A, 0xC0C33333) \
    V(7, 0xC1300000, 0x40D9999A, 0xC0C33333) \
    V(8, 0x00000000, 0x40D9999A, 0xC0C33333) \
    V(9, 0xC1300000, 0x40D9999A, 0xC0C33333) \
    V(10, 0x00000000, 0x41000000, 0xBFE66666) \
    V(11, 0xC1300000, 0x41000000, 0xBFE66666) \
    V(12, 0x00000000, 0x41000000, 0xBFE66666) \
    V(13, 0xC1300000, 0x41000000, 0xBFE66666) \
    V(14, 0x00000000, 0x40466666, 0x40A66666) \
    V(15, 0xC1300000, 0x40466666, 0x40A66666) \
    V(16, 0x00000000, 0x40466666, 0x40A66666) \
    V(17, 0xC1300000, 0x40466666, 0x40A66666) \
    V(18, 0x00000000, 0xC0466666, 0x40A66666) \
    V(19, 0xC1300000, 0xC0466666, 0x40A66666) \
    V(20, 0x00000000, 0xC0466666, 0x40A66666) \
    V(21, 0xC1300000, 0xC0466666, 0x40A66666) \
    V(22, 0x00000000, 0xC1000000, 0xBFE66666) \
    V(23, 0xC1300000, 0xC1000000, 0xBFE66666)

static __inline__ void set_uvs(s32 count, f32 base) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (i % 4 == 0) {
            D_00222B10.uv[i].u = base + 0.0f;
            D_00222B10.uv[i].v = base + 0.0f;
        }
        if (i % 4 == 1) {
            D_00222B10.uv[i].u = base + 1.0f;
            D_00222B10.uv[i].v = base + 0.0f;
        }
        if (i % 4 == 2) {
            D_00222B10.uv[i].u = base + 0.0f;
            D_00222B10.uv[i].v = base + 3.0f;
        }
        if (i % 4 == 3) {
            D_00222B10.uv[i].u = base + 1.0f;
            D_00222B10.uv[i].v = base + 3.0f;
        }
    }
}

static __inline__ vu0_q add_all(vu0_q a, vu0_q b) {
    __asm__("vadd.xyzw %0, %0, %1" : "+j"(a) : "j"(b));
    return a;
}

/* Turns v by the inverse of the quaternion q. */
static __inline__ vu0_q rotate_inverse(vu0_q v, vu0_q q) {
    vu0_q t;
    __asm__("vopmula.xyz ACC, %2, %0\n\tvmsubaw.xyz ACC, %0, %2w\n\tvopmsub.xyz %1, %0, %2\n\t"
            "vopmula.xyz ACC, %2, %1\n\tvmaddaw.xyz ACC, %0, $vf0w\n\tvopmsub.xyz %0, %1, %2"
            : "+j"(v), "=&j"(t) : "j"(q));
    return v;
}

/* The sine and cosine of an angle, from the resident microprogram. */
static __inline__ vu0_q sin_cos(f32 angle) {
    vu0_q pair;
    s32 bits = vu0_word(angle);
    __asm__("qmtc2.ni %1, $vf15" : "=r"(bits) : "0"(bits) : "vf15");
    __asm__("vcallms 0xC60
	qmfc2.i %0, $vf15" : "=r"(pair) : "0"(bits) : "vf15");
    return pair;
}

static __inline__ void unit(vu0_q *vector, vu0_q *saved) {
    vu0_q sum = vu0_reduce_scheduled_xyz(vu0_square(*vector), vu0_ones());
    vu0_q r;
    s32 bits;

    __asm__("qmfc2 %0, %1" : "=r"(bits) : "j"(sum));
    __asm__("vrsqrt Q, $vf0w, %0x" : : "j"(sum));
    saved[0] = sum;
    if (bits) {
        r = vu0_apply_unit_xyz(vector);
        *vector = r;
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r));
        *vector = r;
        saved[1] = r;
    }
}

static __inline__ vu0_q word_x(s64 bits) {
    vu0_q x;
    *(s64 *)&x = bits;
    return x;
}

static __inline__ vu0_q root_two(void) {
    s32 hi;
    vu0_q x;
    __asm__("lui %0, 0x3FB5" : "=r"(hi));
    __asm__("ori %0, %1, 0x4F3" : "=r"(x) : "r"(hi));
    return x;
}

static __inline__ vu0_q scale_word(vu0_q v, vu0_q word) {
    vu0_q x, r;
    __asm__("qmtc2 %1, %0" : "=j"(x) : "r"(word));
    __asm__("vmulx.xyzw %0, %3, %1x" : "=j"(r), "=j"(x) : "1"(x), "j"(v));
    return r;
}

static __inline__ void quat_from(vu0_q *quat, vu0_q axis, f32 angle, vu0_q *saved) {
    vu0_q sum = vu0_reduce_scheduled_xyz(vu0_square(axis), vu0_ones());
    vu0_q *unit = &axis;
    vu0_q pair, r;
    s32 bits;

    __asm__("qmfc2 %0, %1" : "=r"(bits) : "j"(sum));
    __asm__("vrsqrt Q, $vf0w, %0x" : : "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq");
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r));
        *unit = r;
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r));
        saved[1] = r;
        axis = r;
    }
    pair = sin_cos(angle * 0.5f);
    *quat = vu0_sub_y_w(vu0_scale_xyz(axis, pair), vu0_clear(), pair);
}

static __inline__ vu0_q turned(vu0_q v, f32 angle, vu0_q *saved) {
    vu0_q quat;
    quat_from(&quat, vu0_from_quad(vu0_pack(XY(0, 0), vu0_zw_const(0x3F800000))), angle, saved);
    return rotate_inverse(v, scale_word(quat, root_two()));
}

static __inline__ vu0_q scale_by(f32 scale, vu0_q v) {
    return vu0_scale_xyz(v, vu0_float_x(scale));
}

static __inline__ void scale_to(vu0_q *out, f32 scale, vu0_q v) {
    *out = vu0_scale_xyz(v, vu0_float_x(scale));
}

static __inline__ vu0_q transform(vu0_q v, const vu0_q *m) {
    vu0_q r;
    s32 acc;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=r"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=r"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=r"(acc) : "0"(acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r) : "r"(acc), "j"(m[3]), "j"(v));
    return r;
}

static __inline__ vu0_q scale_tenth(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0x3DCCCCCD));
}

void func_L01_0048C618(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q m0[4];
    vu0_q m1[4];
    vu0_q saved[2];
    vu0_q m2[4];
    f32 scroll;
    s32 i;

    if (vars->owner->visible == 0 || vars->owner->alpha == 0) {
        return;
    }
    scroll = -(f32)(D_0021DDB8 % 10) / 20.0f;
    func_0046C880(vars->owner, 0xE, m0);
    func_0046C880(vars->owner, 0xF, m1);

    {
        VERTS_0
        set_uvs(12, scroll);
        for (i = 0; i < 12; i++) {
            if (!(i & 1)) {
                D_00222B10.col[i] = ((s32)((vars->owner->alpha >> 7) * 255.0f) << 24) | 0x204060;
            } else {
                s32 alpha, limit;
                D_00222B10.pos[i] = ({ scale_by((fmax_asm(vars->fD94 / 0.04f, 0.0f) + vars->f1B8 / 0.4f) * 0.5f + func_004725D8(1.5f, 2.5f), D_00222B10.pos[i]); });
                alpha = func_00472590(0x60, 0x30);
                limit = vars->owner->alpha;
                D_00222B10.col[i] = (limit < alpha ? limit : alpha) << 24;
            }
            D_00222B10.pos[i] = scale_tenth(D_00222B10.pos[i]);
            D_00222B10.pos[i] = ({ turned(D_00222B10.pos[i], -1.5707964f, saved); });
            saved[0] = transform(D_00222B10.pos[i], m0);
            D_00222B10.pos[i] = saved[0];
            D_00222B10.pos[i] = add_all(D_00222B10.pos[i], m0[3]);
            D_00222B10.pos[i] = add_all(D_00222B10.pos[i], *D_00221BA0);
        }
        func_0044D2B8(&D_00222B10, 1, 1, 1);
        func_0044D538(&D_00222B10, 0xD);
        func_0044D938(&D_00222B10, 12, 1, 1);
    }

    {
        VERTS_1
        set_uvs(12, scroll);
        for (i = 0; i < 12; i++) {
            if (!(i & 1)) {
                D_00222B10.col[i] = ((s32)((vars->owner->alpha >> 7) * 255.0f) << 24) | 0x204060;
            } else {
                s32 alpha, limit;
                D_00222B10.pos[i] = ({ scale_by(fmax_asm(-vars->fD94 / 0.04f, 0.0f) + vars->f1B8 / 0.4f + func_004725D8(1.5f, 2.5f), D_00222B10.pos[i]); });
                alpha = func_00472590(0x60, 0x30);
                limit = vars->owner->alpha;
                D_00222B10.col[i] = (limit < alpha ? limit : alpha) << 24;
            }
            D_00222B10.pos[i] = scale_tenth(D_00222B10.pos[i]);
            D_00222B10.pos[i] = ({ turned(D_00222B10.pos[i], -1.5707964f, saved); });
            saved[0] = transform(D_00222B10.pos[i], m1);
            D_00222B10.pos[i] = saved[0];
            D_00222B10.pos[i] = add_all(D_00222B10.pos[i], m1[3]);
            D_00222B10.pos[i] = add_all(D_00222B10.pos[i], *D_00221BA0);
        }
        func_0044D2B8(&D_00222B10, 1, 1, 1);
        func_0044D538(&D_00222B10, 0xD);
        func_0044D938(&D_00222B10, 12, 1, 1);
    }

    func_0046C880(vars->owner, 0xC, m2);
    {
        VERTS_2
        set_uvs(24, scroll);
        for (i = 0; i < 24; i++) {
            if (!(i & 1)) {
                D_00222B10.col[i] = ((s32)((vars->owner->alpha >> 7) * 255.0f) << 24) | 0x204060;
            } else {
                s32 alpha, limit;
                D_00222B10.pos[i] = ({ scale_by(vars->f1B8 / 0.4f + func_004725D8(1.5f, 2.5f), D_00222B10.pos[i]); });
                alpha = func_00472590(0x60, 0x30);
                limit = vars->owner->alpha;
                D_00222B10.col[i] = (limit < alpha ? limit : alpha) << 24;
            }
            D_00222B10.pos[i] = scale_tenth(D_00222B10.pos[i]);
            D_00222B10.pos[i] = ({ turned(D_00222B10.pos[i], -1.5707964f, saved); });
            saved[0] = transform(D_00222B10.pos[i], m2);
            D_00222B10.pos[i] = saved[0];
            D_00222B10.pos[i] = add_all(D_00222B10.pos[i], m2[3]);
            D_00222B10.pos[i] = add_all(D_00222B10.pos[i], *D_00221BA0);
        }
        func_0044D2B8(&D_00222B10, 1, 1, 1);
        func_0044D538(&D_00222B10, 0xD);
        func_0044D938(&D_00222B10, 24, 1, 1);
        func_0044D538(&D_00222B10, 0x2C);
        func_0044D938(&D_00222B10, 24, 1, 1);
    }

    {
        VERTS_3
        set_uvs(24, scroll);
        for (i = 0; i < 24; i++) {
            if (!(i & 1)) {
                D_00222B10.col[i] = ((s32)((vars->owner->alpha >> 7) * 255.0f) << 24) | 0x204060;
            } else {
                s32 alpha, limit;
                D_00222B10.pos[i] = ({ scale_by(vars->f1B8 / 0.4f * func_004725D8(1.5f, 2.5f), D_00222B10.pos[i]); });
                alpha = func_00472590(0x60, 0x30);
                limit = vars->owner->alpha;
                D_00222B10.col[i] = (limit < alpha ? limit : alpha) << 24;
            }
            D_00222B10.pos[i] = scale_tenth(D_00222B10.pos[i]);
            D_00222B10.pos[i] = ({ turned(D_00222B10.pos[i], -1.5707964f, saved); });
            saved[0] = transform(D_00222B10.pos[i], m2);
            D_00222B10.pos[i] = saved[0];
            D_00222B10.pos[i] = add_all(D_00222B10.pos[i], m2[3]);
            D_00222B10.pos[i] = add_all(D_00222B10.pos[i], *D_00221BA0);
        }
        func_0044D2B8(&D_00222B10, 1, 1, 1);
        func_0044D538(&D_00222B10, 0xD);
        func_0044D938(&D_00222B10, 24, 1, 1);
        func_0044D538(&D_00222B10, 0x2C);
        func_0044D938(&D_00222B10, 24, 1, 1);
    }
}
