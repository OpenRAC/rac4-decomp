/* Not matching yet: SIZE ours 768 / disc 764 (tools/try_func.py func_004EAFB8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xC];
    u8 count;
} Sequences;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Sequences *sequences;
    u8 pad28[8];
    u8 alpha;
    u8 mode;
    s16 f32;
    u16 flags;
    u8 pad36[0x3A];
    f32 scale;
    u8 pad74[0x4C];
    vu0_q basis[3];
    vu0_q rotation;
} Moby;

typedef struct {
    u8 pad0[8];
    s16 slot;
    u8 padA[0xAE];
    Moby *moby;
} Menu;

typedef struct {
    f32 scale;
    u8 pad4[0xC];
} Size;

extern Menu D_00327A60;
extern Size D_003DB568[];
extern void func_004534A0(vu0_q *, vu0_q *, vu0_q *);
extern void func_004706F0(Moby *);
extern void func_004737F0(Moby *, s32, f32);
extern void func_004EAF58(Moby *, s32);

typedef struct {
    vu0_q q;
} Vector;

/* The quaternion of a turn around an axis, from the sine and cosine of half the angle. */
static __inline__ void axis_quat(vu0_q *out, vu0_q axis, vu0_q lanes) {
    *out = vu0_sub_y_w(vu0_axis_xyz(axis, lanes), vu0_clear(), lanes);
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

static __inline__ void unit_cross(vu0_q *out, vu0_q a, vu0_q b) {
    vu0_q r = cross(a, b);

    vu0_normalize(&r);
    *out = r;
}

/* The first row from the third and the second. */
static __inline__ void finish(vu0_q *m) {
    unit_cross(&m[0], m[2], m[1]);
}

static __inline__ vu0_q unit(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

static __inline__ void finish2(vu0_q *m) {
    vu0_q r = cross(m[2], m[1]);

    vu0_normalize(&r);
    m[0] = r;
}

/* The third row, square to a direction and the second. */
static __inline__ void side(vu0_q *m, vu0_q front) {
    unit_cross(&m[2], front, m[1]);
}

/* Sets up an object shown in a menu: its class, place, size and tilt, and the sequence it plays. */
Moby *func_004EAFB8(s32 kind, s32 sequence, Moby *moby) {
    vu0_q x_axis, y_axis, z_axis;
    vu0_q a, b, turn;
    vu0_q *m;
    vu0_q roll, pitch;
    Size *size;
    s32 vf15;
    u64 none, one;

    if (moby == 0) {
        moby = D_00327A60.moby;
    }
    m = moby->basis;
    func_004EAF58(moby, kind);
    moby->flags &= 0xFFBC;
    moby->alpha = 0xFF;
    size = &D_003DB568[D_00327A60.slot];
    moby->f32 = 0x20;
    moby->mode = 1;
    moby->scale *= size->scale;
    none = vu0_pair_const(0, 0);
    one = vu0_pair_const(0x3F800000, 0);
    z_axis = vu0_pack(none, one);
    y_axis = vu0_pack(vu0_pair_const(0, 0x3F800000), none);
    x_axis = vu0_pack(one, none);
    roll = vu0_c60_apart(-1.00356436f, vf15);
    pitch = vu0_c60_apart(-0.174532920f, vf15);
    axis_quat(&a, y_axis, pitch);
    axis_quat(&b, z_axis, roll);
    moby->position = vu0_pack(vu0_pair_const(0x40A00000, 0x40A00000), vu0_pair_const(0x44610000, 0x3F800000));
    m[0] = z_axis;
    moby->rotation = 0;
    moby->flags |= 0x100;
    func_004534A0(&turn, &a, &b);
    m[1] = vu0_spin_back(x_axis, vu0_scale(turn, vu0_root2_x()));
    m[2] = unit(cross(z_axis, m[1]));
    finish(moby->basis);
    if (sequence >= 0) {
        func_004737F0(moby, sequence, 0.0f);
    } else if (moby->sequences != 0 && moby->sequences->count >= 2) {
        func_004737F0(moby, 1, 0.0f);
    }
    if (!(moby->flags & 4)) {
        func_004706F0(moby);
    }
    return moby;
}
