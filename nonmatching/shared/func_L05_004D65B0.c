/* Not matching yet: BYTES 18/272 (6 words differ) (tools/try_func.py func_L05_004D65B0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf4 */
#include "vu0.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
} Obj;
typedef struct {
    u8 pad0[8];
    f32 f8;
    u8 padC[4];
    vu0_q f10;
    u8 pad20[0x10];
    vu0_q f30;
} Src;

extern f32 func_004725D8(f32, f32);
extern void func_00493668(Obj *, vu0_q *, vu0_q *, vu0_q *, s32);

static __inline__ void set_x(vu0_q *d, f32 x) {
    vu0_q f;
    vu0_q v;
    s64 bits = *(s32 *)&x;
    v = *d;
    __asm__("qmtc2 %2, %1\n\tvaddx.x %0, $vf0, %1x" : "+j"(v), "=&j"(f) : "r"(bits));
    *d = v;
}
static __inline__ void set_y(vu0_q *d, f32 y) {
    vu0_q f;
    vu0_q v;
    s64 bits = *(s32 *)&y;
    v = *d;
    __asm__("qmtc2 %2, %1\n\tvaddx.y %0, $vf0, %1x" : "+j"(v), "=&j"(f) : "r"(bits));
    *d = v;
}
static __inline__ void set_z(vu0_q *d, f32 z) {
    vu0_q f;
    vu0_q v;
    s64 bits = *(s32 *)&z;
    v = *d;
    __asm__("qmtc2 %2, %1\n\tvaddx.z %0, $vf0, %1x" : "+j"(v), "=&j"(f) : "r"(bits));
    *d = v;
}

static __inline__ void sub(vu0_q *d, vu0_q *a, vu0_q *b) {
    vu0_q vb = *b;
    vu0_q va = *a;
    *d = vu0_sub_xyz(va, vb);
}

/* Spawns an effect at the offset between the two positions, with a random velocity scaled by f8. */
void func_L05_004D65B0(Obj *a0, Src *a1) {
    vu0_q v;
    vu0_q d;
    f32 t;
    t = func_004725D8(-1.0f, -0.9f) * a1->f8;
    set_x(&v, t);
    t = func_004725D8(-0.05f, 0.05f) * a1->f8;
    set_y(&v, t);
    t = func_004725D8(-0.05f, 0.05f) * a1->f8;
    set_z(&v, t);
    sub(&d, &a0->f10, &a1->f10);
    func_00493668(a0, &d, &v, &a1->f30, 1);
}
