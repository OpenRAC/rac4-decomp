/* Not matching yet: SIZE ours 536 / disc 552 (tools/try_func.py func_L01_00431CC8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "vu0.h"

typedef struct Class {
    u8 pad0[0x24];
    f32 f24;
} Class;

typedef struct Vars {
    s32 f0;
    s16 f4;
    u8 pad6[2];
    s8 f8;
    s8 f9;
} Vars;

typedef struct Moby Moby;
struct Moby {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[3];
    Class *f24;
    u8 pad28[8];
    u8 f30;
    u8 pad31;
    s16 f32;
    u8 pad34[0x3C];
    f32 f70;
    u8 pad74[0x38];
    Vars *fAC;
    u8 padB0[8];
    Moby *fB8;
    u8 padBC[4];
    vu0_q fC0[3];
    vu0_q fF0;
};

Moby *func_0046B930(s32, s32);
void func_00473A88(Moby *, s32, s32);
void func_00476D60(vu0_q *, vu0_q *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Stores a unit vector. */
static __inline__ void unit_into(vu0_q *out, vu0_q v) {
    *out = unit_of(v);
}

/* Stores a cross product. */
static __inline__ void cross_into(vu0_q *out, vu0_q a, vu0_q b) {
    *out = vu0_cross_xyz(b, a, b);
}

/* The rows of a matrix from a direction and a rough up vector. */
static __inline__ void set_rows(vu0_q *m, vu0_q dir, vu0_q up) {
    unit_into(&m[0], dir);
    cross_into(&m[1], m[0], unit_of(up));
    cross_into(&m[2], m[1], m[0]);
}

/* The size of an object against that of its class; 1 for a dead one. */
static __inline__ f32 size_of(Moby *moby) {
    if (moby != 0 && moby->f20 != 0xFE && moby->f20 != 0xFD) {
        return moby->f70 / moby->f24->f24;
    }
    return 1.0f;
}

/* Copies three rows. */
static __inline__ void copy_rows(vu0_q *to, const vu0_q *from) {
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

/* Makes a muzzle flash that points along a direction, without an owner. */
Moby *func_L01_00431CC8(s32 unused, vu0_q dir, vu0_q up, s32 kind, f32 scale) {
    vu0_q matrix[4];
    Moby *moby = func_0046B930(0x200F, 0x10);
    Vars *vars;

    if (moby == 0 || moby->f20 == 0xFE || moby->f20 == 0xFD) {
        return 0;
    }
    vars = moby->fAC;
    moby->f30 = 0xFF;
    moby->f32 = 0xFF;
    moby->fB8 = 0;
    vars->f8 = -1;
    moby->f70 = scale * size_of(moby->fB8) * 0.4f;
    vars->f0 = kind;
    func_00473A88(moby, 0, -1);
    vars->f9 = -1;
    vars->f4 = 0x2D;
    set_rows(matrix, dir, up);
    func_00476D60(matrix, &moby->fF0);
    copy_rows(moby->fC0, matrix);
    return moby;
}
