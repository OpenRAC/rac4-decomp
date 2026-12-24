#include "common.h"
#include "vu0.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    f32 f10;
    f32 f14;
    s32 f18;
    s32 f1C;
} Vars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[0xAC - 0x32];
    Vars *vars;
    u8 padB0[0xE];
    u8 fBE;
} Moby;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

extern u8 *D_003660F8[];
extern s32 D_0021DDB4[2];
extern u8 D_00222A9C[8];
extern s32 func_L01_003CF898(Moby *);
extern void func_L01_003CF948(Moby *);
extern void func_L01_003CF980(void *);
extern void func_L00_005BDB08(s32);
extern s32 func_L01_005487E0(s32, s32);
extern void func_L00_005C8448(s32);
extern void func_L00_005D72D0(s32);
extern void func_L01_005487C0(u128 *, u128 *);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_004493E8(void *, void (*)(void *), void *);

static __inline__ s32 set_be_flag(Moby *moby) {
    u8 v = moby->fBE;
    if ((v ^ 1) & 1) {
        moby->fBE = v | 1;
        return 1;
    }
    return 0;
}

/* Runs the four states of a hud prompt object: sets its colour and number on entry, drives its pulse and queues its draw callback. */
void func_L01_003CF590(Moby *moby) {
    Vars *vars = moby->vars;

    if (func_L01_003CF898(moby) != 0) {
        return;
    }
    if (D_0021DDB4[0] == 2) {
        return;
    }
    switch (moby->state) {
    case 1:
        if (set_be_flag(moby)) {
            vars->f14 = 1.0f;
            vars->f1C = 0xBF303030;
            vars->f18 = 0x6A;
            vars->f10 = 0.0f;
        }
        break;
    case 2:
        if (set_be_flag(moby)) {
            vars->f14 = 0.81f;
            vars->f18 = -1;
            vars->f1C = 0xCF404040;
            vars->f10 = 0.0f;
        }
        break;
    case 3:
        if (set_be_flag(moby)) {
            vars->f10 = 0.0f;
            vars->f14 = 1.0f;
            vars->f18 = 0x7C;
            vars->f1C = 0xFF303030;
            func_L00_005BDB08(1);
            func_L01_005487E0(*(s32 *)(D_003660F8[0] + 0x2EF0), 1);
            func_L01_005487E0(*(s32 *)(D_003660F8[0] + 0x22F0), 1);
            func_L00_005C8448(0x606060);
            func_L00_005D72D0(0x202020);
        }
        {
            u128 pos[1];
            Vec4 other = {0};
            u8 *hero = D_003660F8[0];
            other.x = *(f32 *)(hero + 0xA0) - 5.0f;
            other.y = *(f32 *)(hero + 0xA4);
            other.z = vu0_lane_z(*(vu0_q *)(hero + 0xA0)) + 1.0f;
            pos[0] = *(u128 *)&other;
            *(u128 *)&other = 0;
            func_L01_005487C0(pos, (u128 *)&other);
        }
        break;
    case 4:
        if (set_be_flag(moby)) {
            vars->f10 = 0.0f;
            vars->f14 = 1.0f;
            vars->f1C = 0xAF303030;
        }
        {
            s32 r;
            do {
                r = func_00472590(0, 2);
            } while (r == vars->f18);
            vars->f10 = func_004725D8(0.0f, 0.2f);
            vars->f14 = func_004725D8(0.8f, 1.0f);
            vars->f18 = r + 0x62;
        }
        break;
    }
    if (moby->f31 != 0) {
        if (vars->f18 != 0x7C || moby->state == 3) {
            func_004493E8(D_00222A9C, func_L01_003CF980, moby);
        }
    }
    func_L01_003CF948(moby);
}
