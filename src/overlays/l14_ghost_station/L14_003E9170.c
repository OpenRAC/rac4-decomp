#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x10];
    s32 f10;
} Class;

typedef struct {
    u8 pad00[0x14];
    s32 f14;
    Moby *f18;
    Moby *f1C;
} Vars;

struct Moby {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0x3];
    Class *f24;
    u8 pad28[0x2D];
    u8 f55;
    u8 pad56[0x13];
    u8 f69;
    u8 pad6A[0x2E];
    s32 f98;
    u8 pad9C[0x10];
    Vars *fAC;
    u8 padB0[0xE];
    u8 fBE;
};

typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *f1C;
} Sound;

extern Sound *func_00453EB0(s16);
extern void func_004737F0(Moby *, s32, f32);
extern void func_00473A88(Moby *, s32, s32);
extern void func_004DFF28(s32 *, Moby *, s32);
extern void func_004E1AE8(s32);
extern void func_L14_003E8F98(Moby *, Moby *, s32, vu0_q, f32 *);
extern s32 func_L14_003E94E0(Moby *);
extern s32 func_L14_003E9668(Moby *);

/* 1 the first time it is asked in a state. */
static __inline__ s32 state_begins(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void stop_sound(Moby *moby, s32 *handle) {
    Sound *sound = func_00453EB0(*handle);

    if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {
        func_004E1AE8(*handle);
        *handle = -1;
    }
}

static __inline__ vu0_q pair(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

static __inline__ void place(Moby *moby, Moby **part, s32 index) {
    f32 turn[4];

    turn[0] = 0.0f;
    turn[1] = 0.0f;
    turn[2] = 1.5708f;
    turn[3] = 0.0f;
    func_L14_003E8F98(moby, *part, index, pair(vu0_xy_const(0, 0x40A00000), vu0_z_const(0)), turn);
}

/* Updates a door with two leaves: waits for somebody near, opens, stays open while they are there, closes, and keeps
   both leaves in their places. */
void func_L14_003E9170(Moby *moby) {
    Vars *vars = moby->fAC;

    if (vars == 0) {
        return;
    }
    if (moby->f20 == 0) {
        func_L14_003E94E0(moby);
        return;
    }
    switch (moby->f20) {
    case 1:
        moby->f55 |= 0x10;
        if (state_begins(moby)) {
            func_004DFF28(&vars->f14, moby, 0);
        }
        if (moby->f55 & 2) {
            func_004737F0(moby, 0, 0.0f);
            func_00473A88(moby, 2, -1);
        }
        break;
    case 2:
        if (state_begins(moby)) {
            stop_sound(moby, &vars->f14);
        }
        if (moby->f69 != 1 && func_L14_003E9668(moby)) {
            func_004737F0(moby, 1, 0.0f);
            func_00473A88(moby, 3, -1);
        }
        break;
    case 3:
        moby->f55 |= 0x10;
        if (state_begins(moby)) {
            func_004DFF28(&vars->f14, moby, 0);
        }
        if (moby->f55 & 2) {
            func_004737F0(moby, 2, 0.0f);
            func_00473A88(moby, 4, -1);
        }
        break;
    case 4:
        if (state_begins(moby)) {
            moby->f98 = 0;
            stop_sound(moby, &vars->f14);
        }
        if (moby->f69 == 1 || !func_L14_003E9668(moby)) {
            moby->f98 = moby->f24->f10;
            func_004737F0(moby, 3, 0.0f);
            func_00473A88(moby, 1, -1);
        }
        break;
    }
    if (vars->f18 != 0) {
        place(moby, &vars->f18, 0);
    }
    if (vars->f1C != 0) {
        place(moby, &vars->f1C, 1);
    }
}
