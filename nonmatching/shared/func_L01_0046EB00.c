/* Not matching yet: BYTES 31/236 (tools/try_func.py func_L01_0046EB00 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf5 */
#include "vu0.h"

typedef struct Obj {
    u8 pad0[0xC0];
    vu0_q fC0[3];
} Obj;

extern f32 func_004725D8(f32, f32);

/* The microprogram at 0xC60: sine and cosine of an angle in x and y. */
static __inline__ vu0_q c60_lanes(f32 angle) {
    s32 word = vu0_word(angle);
    s32 vf15;
    vu0_q lanes;
    __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(word) : "vf15");
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(lanes) : "h"(vf15), "0"(word) : "vf15");
    return vu0_from_quad(lanes);
}
/* Cross product, keeping the old w. */
static __inline__ vu0_q cross_of(vu0_q old, vu0_q a, vu0_q b) {
    s32 acc;
    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
    __asm__("vopmsub.xyz %0, %2, %3" : "+j"(old) : "l"(acc), "j"(b), "j"(a));
    return old;
}

/* The quaternion of a turn around an axis. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 angle) {
    vu0_q lanes = c60_lanes(angle * 0.5f);
    return vu0_sub_y_w(vu0_scale_xyz(axis, lanes), vu0_clear(), lanes);
}

typedef struct { vu0_q q; } Vector;
static __inline__ void set_axis(vu0_q *p) {
    *p = vu0_rotated_axis();
}
static __inline__ void copy_to(vu0_q *p, const vu0_q *q) {
    *p = *q;
}
static __inline__ void put(vu0_q *p, vu0_q v) {
    *p = v;
}
/* Turns an object around z by a random angle. */
void func_L01_0046EB00(Obj *o) {
    vu0_q *m = o->fC0;
    vu0_q side; vu0_q z[1];
    f32 angle;

    side = vu0_pack(vu0_pair_const(0x3F800000, 0), vu0_pair_const(0, 0));
    z[0] = vu0_rotated_axis();
    m[2] = z[0];
    angle = func_004725D8(0.0f, 180.0f) * 0.017453292f;
    o->fC0[0] = vu0_spin_back(side, vu0_scale(axis_quat(m[2], angle), vu0_root2_x()));
    m[1] = vu0_cross_xyz(o->fC0[0], m[2], o->fC0[0]);
}
