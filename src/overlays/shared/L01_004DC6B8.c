/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;
typedef struct Shape {
    char _p0[0x10];
    s32 f10;
    char _p14[0x10];
    f32 f24;
} Shape;
typedef struct Vars {
    char _p0[0x76];
    s16 f76;
    char _p78[0x98];
    vu0_q f110;
    char _p120[0x460];
    s32 f580;
    s32 f584;
    char _p588[0xC];
    s32 f594;
    f32 f598;
    f32 f59C;
    f32 f5A0;
    char _p5A4[0x4];
    s16 f5A8;
    u8 f5AA;
    char _p5AB[1];
    Moby *f5AC;
} Vars;
struct Moby {
    char _p0[0x10];
    vu0_q f10;
    u8 f20;
    char _p21[3];
    Shape *f24;
    char _p28[0x3F];
    u8 f67;
    char _p68[2];
    u16 f6A;
    char _p6C[4];
    f32 f70;
    char _p74[0x24];
    s32 f98;
    char _p9C[0x10];
    Vars *fAC;
    char _pB0[0xE];
    u8 fBE;
};
typedef struct Sound {
    char _p0[0x10];
    u8 f10;
    char _p11[0xB];
    Moby *f1C;
} Sound;

s32 D_00222290 = 0;
extern s32 D_00222A98;
extern s32 D_00222B20;
extern u8 D_L01_003AB700[];
extern void func_L01_004DD978(Moby *);
extern void func_L01_00591C70(Moby *, s32);
extern Sound *func_00453EB0(s16);
extern s32 func_004E1F90(s32, s32, Moby *);
extern void func_004E1AE8(s16);
extern void func_L01_004DDBF8(Moby *);
extern void func_L01_004DDB28(Moby *);
extern void func_L01_004DCDA0(Moby *);
extern void func_00473A88(Moby *, s32, s32);
extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern s32 func_L01_005A0CF8(Moby *, s32, void *);
extern void func_0044E7C8(void *, Moby *, vu0_q, s32, s32, s32, s32, f32);
extern void func_004771B0(Moby *, s32);
extern void func_004706F0(Moby *);

static inline s32 first_time(Moby *moby, s32 bit) {
    if ((moby->fBE ^ bit) & bit) {
        moby->fBE |= bit;
        return 1;
    }
    return 0;
}

static inline s32 sound_alive(Moby *moby, s16 handle) {
    s32 alive = 0;
    Sound *sound = func_00453EB0(handle);
    if (sound != 0 && moby == sound->f1C) {
        alive = sound->f10 != 0;
    }
    return alive;
}

static inline s32 first_time_in_mode(Moby *moby, s32 bit) {
    if (!(moby->fBE & bit)) {
        moby->fBE |= bit;
        return 1;
    }
    return 0;
}

// Runs one tick of a two-part device: it opens, idles, closes, waits, sounds its alarm, and its attached object follows.
void func_L01_004DC6B8(Moby *moby) {
    Vars *vars = moby->fAC;
    if (vars == 0) {
        return;
    }
    switch (moby->f20) {
    case 0:
        func_L01_004DD978(moby);
        return;
    case 1:
        if (first_time(moby, 1)) {
            vars->f598 = 0.0f;
            vars->f59C = 0.0f;
            func_L01_00591C70(moby, 1);
            if (vars->f5AC != 0) {
                vars->f5AC->f98 = vars->f5AC->f24->f10;
            }
        }
        if (!sound_alive(moby, vars->f5A8)) {
            vars->f5A8 = func_004E1F90(0, 4, moby);
        }
        func_L01_004DDBF8(moby);
        switch (moby->f67) {
        case 1:
            if (first_time_in_mode(moby, 0x20)) {
                vars->f5A0 = 0.0f;
            }
            vars->f5A0 += 0.05f;
            if (vars->f5A0 >= 1.0f) {
                vars->f5A0 = 1.0f;
                func_L01_00591C70(moby, 2);
            }
            vars->f59C = vars->f5A0 * vars->f580 / 100.0f;
            break;
        case 2:
            if (first_time_in_mode(moby, 0x20)) {
                vars->f5A0 = 0.0f;
            }
            vars->f5A0 += 0.05f;
            if (vars->f5A0 >= 1.0f) {
                vars->f5A0 = 1.0f;
                func_00473A88(moby, 2, -1);
            }
            vars->f598 = vars->f5A0 * vars->f584 / 100.0f;
            break;
        }
        func_L01_004DDB28(moby);
        func_004493E8(&D_00222A98, func_L01_004DCDA0, moby);
        if (vars->f76 > 0) {
            func_00473A88(moby, 3, -1);
        }
        break;
    case 2:
        if (first_time(moby, 1)) {
            vars->f598 = vars->f584 / 100.0f;
            vars->f59C = vars->f580 / 100.0f;
        }
        func_L01_004DDB28(moby);
        func_004493E8(&D_00222A98, func_L01_004DCDA0, moby);
        func_L01_004DDBF8(moby);
        if (vars->f76 > 0) {
            func_00473A88(moby, 3, -1);
        }
        if (!sound_alive(moby, vars->f5A8)) {
            vars->f5A8 = func_004E1F90(0, 4, moby);
        }
        break;
    case 3:
        if (first_time(moby, 1)) {
            func_004E1AE8(vars->f5A8);
            vars->f5A8 = -1;
            func_004E1F90(1, 0, moby);
            vars->f5A0 = 0.0f;
        }
        vars->f5A0 += 0.06666667f;
        if (vars->f5A0 >= 1.0f) {
            vars->f5A0 = 1.0f;
            vars->f59C = 0.0f;
            vars->f598 = 0.0f;
            if (vars->f5AA) {
                func_00473A88(moby, 6, -1);
            } else {
                func_00473A88(moby, 4, -1);
            }
            if (vars->f5AC != 0) {
                vars->f5AC->f98 = 0;
            }
        }
        vars->f598 = vars->f584 * (1.0f - vars->f5A0) / 100.0f;
        vars->f59C = vars->f580 * (1.0f - vars->f5A0) / 100.0f;
        func_L01_004DDB28(moby);
        func_004493E8(&D_00222A98, func_L01_004DCDA0, moby);
        break;
    case 4:
        if (first_time(moby, 1)) {
            vars->f76 = 0x384;
        }
        if (!func_L01_005A0CF8(moby, 1, D_L01_003AB700)) {
            func_00473A88(moby, 5, -1);
        }
        if (D_00222290 != 0) {
            func_00473A88(moby, 1, -1);
            vars->f76 = 0;
            D_00222290 = 0;
        }
        if (!sound_alive(moby, vars->f5A8)) {
            vars->f5A8 = func_004E1F90(4, 4, moby);
        }
        break;
    case 5:
        if (first_time(moby, 1)) {
            vars->f594 = 0;
        }
        if (!sound_alive(moby, vars->f5A8)) {
            vars->f5A8 = func_004E1F90(4, 4, moby);
        }
        if (moby->f6A == 0xF0) {
            func_004E1F90(2, 0, moby);
        }
        if (++moby->f6A == 0x12C) {
            func_004E1AE8(vars->f5A8);
            vars->f5A8 = -1;
            func_00473A88(moby, 1, -1);
        }
        if (vars->f76 > 0) {
            func_00473A88(moby, 4, -1);
        }
        func_0044E7C8(&D_00222B20, moby, 0, 0xFFFF, 0xFF804020, 2, 3, 1.0f);
        break;
    case 6:
        break;
    }
    func_004771B0(moby, 0);
    vars->f110 = moby->f10;
    vars->f110 = vu0_add_z(vars->f110, vu0_float_x(vars->f59C + 1.0f));
    if (vars->f5AC != 0) {
        vars->f5AC->f10 = vars->f110;
        vars->f5AC->f70 = vars->f5AC->f24->f24 * vars->f598 * 0.9f;
        func_004706F0(vars->f5AC);
    }
}
