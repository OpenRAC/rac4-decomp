/* Not matching yet: BYTES 15/264 (tools/try_func.py func_L04_0049F2C8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    void *fAC;
    u8 padB0[0xC];
    s16 fBC;
    u8 padBE[2];
    vu0_q fC0[3];
    vu0_q fF0;
} Moby;

extern vu0_q D_0023EE80;
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_00476D60(vu0_q *, vu0_q *);

typedef struct {
    vu0_q q;
} Vector;

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* Turns an object so that it stands upright on the surface under it. */
void func_L04_0049F2C8(Moby *moby) {
    u32 axes = (u32)moby->fC0;
    Vector start, end;

    start.q = moby->f10;
    start.q = vu0_add_xyz(start.q, *(vu0_q *)(axes + 0x20));
    end.q = moby->f10;
    end.q = vu0_add_xyz(end.q, vu0_scale_xyz(*(vu0_q *)(axes + 0x20), vu0_const_x(0xC0000000)));
    if (func_00441088(&start.q, &end.q, 4, moby, 0) != 0) {
        vu0_q up = unit_of(D_0023EE80);
        vu0_q *m = moby->fC0;
        vu0_q side;

        m[2] = up;
        side = cross(up, m[0]);
        m[1] = side;
        m[0] = cross(side, up);
        func_00476D60(m, &moby->fF0);
    }
}
