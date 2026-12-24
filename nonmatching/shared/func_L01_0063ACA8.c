/* Not matching yet: BYTES 67/576 (tools/try_func.py func_L01_0063ACA8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "vu0.h"
#define CALL(angle, vf15) \
    __extension__({ \
        vu0_q lanes_; \
        s32 p1_; \
        __asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle)); \
        __asm__("qmtc2.ni %2, $vf15" : "=h"(vf15), "=r"(p1_) : "r"(lanes_) : "vf15"); \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(lanes_) : "h"(vf15) : "vf15"); \
        lanes_; \
    })
static __inline__ vu0_q sum_acc(vu0_q v, vu0_q ones) {
    vu0_q sum;
    s32 acc;
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(ones), "j"(v), "l"(acc));
    return sum;
}
static __inline__ vu0_q scale_q(vu0_q v) {
    __asm__("vmulq.xyz %0, %0, Q" : "+j"(v));
    return v;
}
/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q r;
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(v, v), vu0_ones(), &saved[1]);
    vu0_q *unit = &r;
    s32 bits;

    r = v;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    vu0_start_unit(sum, &saved[0]);
    if (bits) {
        __asm__("vwaitq" : : );
        *unit = scale_q(*unit);
    } else {
        vu0_q zero;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        saved[1] = zero;
        r = zero;
    }
    return r;
}
static __inline__ vu0_q sback(vu0_q v, vu0_q q) {
    vu0_q t;
    vu0_q r;
    s32 acc;
    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q), "j"(v));
    __asm__("vmsubaw.xyz ACC, %2, %3w" : "=l"(acc) : "0"(acc), "j"(v), "j"(q));
    __asm__("vopmsub.xyz %0, %2, %3" : "=j"(t) : "l"(acc), "j"(v), "j"(q));
    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q), "j"(t));
    __asm__("vmaddaw.xyz ACC, %2, $vf0w" : "=l"(acc) : "0"(acc), "j"(v));
    __asm__("vopmsub.xyz %0, %2, %3" : "=j"(r), "+l"(acc) : "j"(t), "j"(q), "0"(v));
    return r;
}
/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_from_quad(CALL(angle * 0.5f, vf15));
    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;
    axis_quat(&quat, axis, angle);
    *out = sback(in, vu0_scale(quat, vu0_root2_x()));
}
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b) {
    s32 acc;
    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
    __asm__("vopmsub.xyz %0, %2, %3" : "+j"(old) : "l"(acc), "j"(b), "j"(a));
    return old;
}
static __inline__ vu0_q turned(vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;
    axis_quat(&quat, axis, angle);
    return sback(in, vu0_scale(quat, vu0_root2_x()));
}
static __inline__ void spin_in(vu0_q *v, vu0_q axis, f32 angle) {
    vu0_q quat;
    axis_quat(&quat, axis, angle);
    *v = sback(*v, vu0_scale(quat, vu0_root2_x()));
}
static __inline__ void resize_in(vu0_q *v, f32 length) {
    *v = vu0_resize(*v, length);
}
static __inline__ vu0_q own_resize(vu0_q v, f32 length) {
    vu0_q r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits, word, acc, q;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = v; __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(v), "=h"(q) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(v));
    }
    return v;
}
typedef struct Ship {
    u8 pad0[0x5C0];
    vu0_q f5C0;
    u8 pad5D0[0x14B0];
    vu0_q f1A80;
} Ship;

extern f32 func_00453928(f32);

typedef struct { u8 f; } Flag;
static __inline__ u8 less(f32 a, f32 b) {
    Flag r;
    r.f = a < b;
    return r.f;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), &saved[0]);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The direction from a point to the ship, held within an angle of the ship's own direction, at a given length. */
void func_L01_0063ACA8(Ship *ship, vu0_q *out, vu0_q *from, f32 length, f32 unused, f32 angle) {
    *out = vu0_sub_xyz(ship->f1A80, *from);
    *out = unit_of(*out);
    if (less(dot(*out, ship->f5C0), func_00453928(angle))) {
        turn_about(out, ship->f5C0, cross(*out, ship->f5C0, *out), angle);
        *out = own_resize(*out, length);
    } else {
        *out = vu0_scale_xyz(*out, vu0_float_x(length));
    }
}
