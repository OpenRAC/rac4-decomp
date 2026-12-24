/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec4;

typedef struct {
    u8 pad0[0x10];
    Vec4 f10;
    u8 pad20[0xD0];
    vu0_q fF0;
} Moby;

typedef struct {
    u32 f0;
    u32 f4;
    u8 pad8[4];
    s32 fC;
    f32 f10;
    f32 f14;
    s32 f18;
    u8 pad1C[0xC];
    f32 f28;
    u8 pad2C[6];
    u8 f32;
    u8 f33;
    u8 pad34[0x20];
    void *f54;
    u8 pad58[0x18];
    s32 f70;
    u8 pad74[8];
    s32 f7C;
    u8 pad80[0x38];
    f32 fB8;
    f32 fBC;
    u8 padC0[0x10];
    f32 fD0;
    f32 fD4;
    u8 padD8[8];
    f32 fE0;
    f32 fE4;
    s32 fE8;
    u8 padEC[4];
    s32 fF0;
    s32 fF4;
    u8 padF8[0x28];
    vu0_q f120;
} Mover;

extern s32 D_0021DDB8;
extern Mover *func_004765F0(void *);
extern void func_00478018(void *, void *, vu0_q, vu0_q *, vu0_q *, vu0_q *);
extern s32 func_00483B08(void *, void *, s32);
extern s32 func_00488828(Moby *);
extern void func_00483650(void *, void *, vu0_q *, f32);

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

/* A position moved by one step. */
static __inline__ vu0_q moved(vu0_q step, vu0_q pos) {
    return vu0_add_xyz(pos, step);
}

/* Is the ground under the mover of a kind that it may not enter? */
static __inline__ s32 is_barred(Mover *mover, f32 z, f32 slack) {
    s32 barred = 0;

    if (z <= mover->fE4 + slack && !(mover->f0 & 0x80)) {
        barred = (mover->f18 >> mover->fE8) & 1;
    }
    return barred;
}

/* Moves an object by one step over the ground: stops it in front of edges, slopes and barred ground, sets it down, and counts its frames on the ground and in the air. */
s32 func_L01_005AB720(Moby *moby, vu0_q move, f32 speed) {
    Mover *mover = func_004765F0(moby);
    f32 old, slack;
    s32 loose, air;

    if (mover == 0) {
        return 0;
    }
    if (mover->f33 == 0) {
        return 0;
    }
    if (mover->f32 != 0) {
        return 0;
    }
    if (mover->f70 >= D_0021DDB8) {
        return 0;
    }
    if (mover->f4 & 0x100000) {
        return 0;
    }
    if (mover->f4 & 0x100) {
        return 0;
    }
    old = mover->fBC;
    if (mover->f54 != 0) {
        func_00478018(moby, mover->f54, moby->f10.q, &moby->fF0, &moby->f10.q, &moby->fF0);
    }
    mover->f120 = move;
    mover->fB8 = mover->fBC = length(move);
    mover->fD0 = mover->fD4 = speed;
    if (!(mover->f0 & 0x400)) {
        func_00483B08(moby, mover, 0);
    }
    slack = 0.1f;
    loose = func_00488828(moby) == 0;
    if (loose) {
        slack = 0.0f;
    }
    if (!(mover->f0 & 0x800)) {
        vu0_q spot = moved(mover->f120, moby->f10.q);
        vu0_q pos;
        s32 barred, edge, steep, low;
        f32 height;

        func_00483650(moby, mover, &spot, 0.0f);
        barred = is_barred(mover, moby->f10.f[2], slack);
        edge = 0;
        pos = moby->f10.q;
        height = mover->fE4;
        if (!loose && mover->fF0 != 0 && (mover->f0 & 2) && height < vec_z(pos) - mover->f14) {
            edge = 1;
        }
        steep = 0;
        if (!loose && mover->fF0 != 0 && (mover->f0 & 2) && mover->fE0 > mover->f28 && height < vec_z(pos)) {
            steep = 1;
        }
        height = mover->f10;
        low = moby->f10.f[2] + height < mover->fE4;
        if (barred || edge || low || steep) {
            mover->fBC = 0.0f;
            func_00483650(moby, mover, &moby->f10.q, mover->fBC);
        } else {
            moby->f10.q = spot;
        }
    } else {
        moby->f10.q = moved(mover->f120, moby->f10.q);
    }
    air = mover->fE4 + slack < vec_z(moby->f10.q);
    if ((u8)air) {
        mover->fF0 = 0;
        mover->fF4++;
    } else {
        moby->f10.q = vu0_set_z(moby->f10.q, vu0_float_x(mover->fE4));
        mover->fF4 = 0;
        mover->fF0++;
        if (mover->fE0 < mover->f28) {
            mover->f7C = 0;
        }
    }
    if (mover->fF0 == 1) {
        mover->f4 |= 0x800;
    }
    if (mover->fBC != old || mover->fF0 == 1 || mover->fF4 == 1) {
        mover->fC = 1;
    }
    mover->fBC = 0.0f;
    mover->f4 |= 0x100000;
    return 1;
}
