/* Not matching yet: SIZE ours 896 / disc 880 (tools/try_func.py func_L00_00592008 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
/* Scale *v to length one in place; a zero vector stays zero. */
static __inline__ void normalize(vu0_q *v) {
    vu0_q product, sum, r;
    vu0_q saved[2];
    s32 bits;

    product = vu0_square(*v);
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(vu0_ones()), "j"(product), "m"(saved[1]));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    __asm__("vrsqrt Q, $vf0w, %1x" : "=m"(saved[1]) : "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq" : : "m"(saved[1]));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(*v));
        *v = r;
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r));
        *v = saved[1] = r;
    }
}

/* Sine and cosine of an angle in x and y, from the VU0 microprogram at 0xC60. */
static __inline__ vu0_q sin_cos(f32 angle) {
    vu0_q pair;
    s32 bits;

    __asm__("qmtc2.ni %0, $vf15" : "=r"(bits) : "0"(vu0_word(angle)) : "vf15");
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(pair) : "r"(bits) : "vf15");
    return pair;
}

/* The quaternion that turns by an angle about a unit axis. */
static __inline__ vu0_q axis_angle(vu0_q axis, f32 angle) {
    vu0_q pair = vu0_from_quad(sin_cos(angle * 0.5f));

    return vu0_sub_y_w(vu0_scale_xyz(axis, pair), vu0_clear(), pair);
}

/* v times the constant whose bits are given. */
static __inline__ vu0_q scale_bits(vu0_q v, vu0_q k) {
    vu0_q r;

    __asm__("vmulx.xyzw %0, %1, %2x" : "=j"(r) : "j"(v), "j"(k));
    return r;
}

/* v turned by a quaternion the other way. */
static __inline__ vu0_q rotate_back(vu0_q v, vu0_q q) {
    vu0_q t;

    q = scale_bits(q, vu0_const_x(0x3FB504F3));
    __asm__("vopmula.xyz ACC, %1, %2\n\tvmsubaw.xyz ACC, %2, %1w\n\tvopmsub.xyz %0, %2, %1" : "=&j"(t) : "j"(q), "j"(v) : "memory");
    __asm__("vopmula.xyz ACC, %1, %2\n\tvmaddaw.xyz ACC, %0, $vf0w\n\tvopmsub.xyz %0, %2, %1" : "+j"(v) : "j"(q), "j"(t) : "memory");
    return v;
}

/* v's xyz times the constant whose bits are given. */
static __inline__ vu0_q scale_xyz_bits(vu0_q v, vu0_q k) {
    vu0_q r;

    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(r) : "0"(v), "j"(k));
    return r;
}

static __inline__ void quaternion_about(vu0_q *out, vu0_q axis, f32 angle) {
    normalize(&axis);
    *out = axis_angle(axis, angle);
}

/* v turned about an axis of any length. */
static __inline__ void turn_about(vu0_q *out, vu0_q v, vu0_q axis, f32 angle) {
    vu0_q q;

    quaternion_about(&q, axis, angle);
    *out = rotate_back(v, q);
}

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x20 - 0x11];
    vu0_q f20;
    u8 pad30[0x40 - 0x30];
    void *f40;
} Type2;

typedef struct {
    s32 f0;
    f32 f4;
    s32 f8;
} Type1;

typedef struct {
    u8 pad0[8];
    Type1 *f8;
} Type0;

extern Type2 *func_00453EB0(s16);
extern f32 func_L00_005F0328(vu0_q);
extern s32 func_L00_0066D510(s32, s32, void *, s32);
extern s32 func_L00_0066D6B0(s16, s32);
extern vu0_q D_0022C9C0[];
f32 D_00222008 = 0.0f;
f32 D_0021DE04 = 0.0f;

static __inline__ s32 is_below(f32 a, f32 b) {
    return a < b;
}

static __inline__ s32 is_playing(s32 handle, Type0 *self) {
    s32 playing = 0;
    Type2 *slot = func_00453EB0(handle);

    if (slot != NULL && self == slot->f40) {
        playing = slot->f10 != 0;
    }
    return playing;
}

/* Loops an ambience whose volume follows how much of a circle round the camera lies under the sky. */
void func_L00_00592008(Type0 *self) {
    vu0_q sample, offset, axis;
    Type1 *vars = self->f8;
    Type2 *slot;
    f32 coverage, angle;
    u64 zw, xy;

    coverage = 0.0f;
    zw = vu0_pair_const(0, 0x3F800000);
    xy = vu0_pair_const(0x40800000, 0);
    offset = vu0_pack(xy, zw);
    xy = vu0_xy_zero();
    zw = vu0_pair_const(0x3F800000, 0);
    axis = vu0_pack(xy, zw);
    angle = 0.0f;
    do {
        turn_about(&sample, offset, axis, angle);
        sample = vu0_add_xyz(D_0022C9C0[0], sample);
        if ((u8)is_below(func_L00_005F0328(sample), ((f32 *)D_0022C9C0)[2])) {
            coverage += 0.05f;
        }
        angle += 0.31415927f;
    } while (angle < 6.2831855f);
    if (D_00222008 < coverage) {
        D_00222008 += D_0021DE04 * 0.2f;
    } else {
        D_00222008 -= D_0021DE04 * 0.75f;
    }
    if (D_00222008 > 1.0f) {
        D_00222008 = 1.0f;
    } else if (D_00222008 < 0.0f) {
        D_00222008 = 0.0f;
    }
    if (is_playing(vars->f8, self)) {
        func_L00_0066D6B0(vars->f8, (s32)((vars->f4 + D_00222008) / (vars->f4 + 1.0f) * 1024.0f));
    }
    slot = func_00453EB0(vars->f8);
    if (slot != NULL) {
        slot->f20 = D_0022C9C0[0];
    }
    if (!is_playing(vars->f8, self)) {
        vars->f8 = func_L00_0066D510(vars->f0, 0x15, self, 0x400);
    }
}
