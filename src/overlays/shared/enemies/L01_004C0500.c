#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Sub24_4C0500;

typedef struct {
    u8 pad0[0x6A];
    s16 f6A;
    s16 f6C;
    u8 pad6E[0x72];
    u8 fE0;
    u8 padE1[3];
    f32 fE4;
    s32 fE8;
    u8 padEC[4];
    u32 fF0;
    u8 padF4[0xC];
    f32 f100;
    f32 f104;
    u8 pad108[0xC];
    f32 f114;
    u8 pad118[0x199];
    u8 f2B1;
    u8 pad2B2[6];
    u8 f2B8;
    u8 pad2B9[0x8F];
    f32 f348;
    s32 f34C;
    u8 f350;
    u8 f351;
    u8 f352;
    u8 pad353[9];
    f32 f35C;
    u8 pad360[0x18];
    u8 f378;
    u8 pad379;
    u8 f37A;
    u8 pad37B[3];
    u8 f37E;
    u8 pad37F[0x61];
    u8 f3E0;
    u8 pad3E1[0x7F];
    u8 f460;
    u8 f461;
    u8 pad462[0x32];
    f32 f494;
    u8 pad498[0x26];
    u8 f4BE;
    u8 pad4BF[0x1F];
    u8 f4DE;
    u8 pad4DF;
    vu0_q f4E0;
} Vars4C0500;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    Sub24_4C0500 *f24;
    u8 pad28[0xC];
    u16 f34;
    u16 f36;
    u8 pad38[0x38];
    f32 f70;
    u8 pad74[0x38];
    Vars4C0500 *fAC;
} Moby4C0500;

typedef struct {
    u8 pad0[0x160];
    u64 f160;
} Sub39EF08;

extern Sub39EF08 trooper_motion_params;

extern s32 rand_below(s32);
extern void func_L01_005A8C40(Moby4C0500 *);
extern void func_00484098(Moby4C0500 *);
extern void func_00488870(Moby4C0500 *, f32, f32, f32, f32);
extern void func_004888E0(Moby4C0500 *, f32, f32, f32, f32, f32, f32, f32);
extern void func_00488980(Moby4C0500 *, f32, f32, f32);
extern void func_004844E0(Moby4C0500 *, Sub39EF08 *, s32);
extern void func_L01_005BAEC0(void *, vu0_q *, u32, f32, f32);
extern void func_0047BC38(Moby4C0500 *, s32);
extern void func_L01_005B0B70(Moby4C0500 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0056E7F8(Moby4C0500 *);
extern void func_004887D8(Moby4C0500 *, s32);
extern void func_L01_005A8928(Moby4C0500 *);
extern void moby_set_state(Moby4C0500 *, s32, s32);
extern void moby_pool_release(Moby4C0500 *);
extern f32 rand_range_signed(f32, f32);

/* On state 0, sets up the trooper: physics, health, attack damage defaults and home point, then
   picks its starting state. Returns 1 when it did, else 0. */
s32 func_L01_004C0500(Moby4C0500 *moby) {
    Vars4C0500 *pvars;
    s32 a0;

    if (moby->f20 != 0) {
        return 0;
    }

    pvars = moby->fAC;
    if (rand_below(2) != 0) {
        moby->f34 |= 0x8000;
    }

    func_L01_005A8C40(moby);
    func_00484098(moby);
    func_00488870(moby, 1.0f, 0.4f, 1.0f, 2.0f);
    func_004888E0(moby, 0.004166667f, 0.004166667f, 0.033333335f, 0.116666675f, 0.0f, 0.0f, 0.0f);
    func_00488980(moby, 0.0069813174f, 0.0069813174f, 0.20943953f);
    func_004844E0(moby, &trooper_motion_params, 0);

    trooper_motion_params.f160 |= 8;
    trooper_motion_params.f160 |= 0x10;
    pvars->f100 = 0.75f;
    pvars->f104 = 1.25f;
    pvars->fF0 |= 0x202;
    pvars->f114 = 15.0f;
    func_L01_005BAEC0(&pvars->f3E0, &moby->f10, 0x8300, 1.0f, 4.0f);
    pvars->f6A = 1;
    pvars->f6C = 3;
    func_0047BC38(moby, 8);

    pvars->f378 = 0x14;
    pvars->f37A = 0xE;
    pvars->f37E = 0;
    pvars->f35C = 1.5f;
    pvars->f34C = (pvars->f34C < 2) ? 0xF : pvars->f34C;
    pvars->f348 = (f32)pvars->f34C;
    pvars->f350 = (pvars->f350 != 0) ? pvars->f350 : 0xA;
    pvars->f351 = (pvars->f351 != 0) ? pvars->f351 : 2;
    pvars->f352 = (pvars->f352 != 0) ? pvars->f352 : 3;

    func_L01_005B0B70(moby, 0xD, -1, 0, 0xC, 0xFFFF, 0xFFFF, -1, -1);
    pvars->fE4 = 1.5f;
    pvars->fE8 = 4;
    pvars->f2B1 = 1;
    pvars->fE0 = 0;
    moby->f36 |= 0x10;
    moby->f70 = moby->f24->f24 * 0.85f;
    pvars->f4E0 = moby->f10;
    pvars->f494 = rand_range_signed(10.0f, 30.0f);
    pvars->f4BE = 1;
    pvars->f2B8 = 0;

    if (pvars->f460 != 0) {
        func_L01_0056E7F8(moby);
        if (pvars->f4DE != 0) {
            func_004887D8(moby, 0);
            moby_set_state(moby, 0x11, -1);
        } else if (pvars->f461 == 0) {
            func_L01_005A8928(moby);
            moby_set_state(moby, 0xE, -1);
        } else {
            moby_set_state(moby, 0xF, -1);
        }
    } else {
        func_L01_0056E7F8(moby);
        moby_pool_release(moby);
        func_L01_005A8928(moby);
        moby_set_state(moby, 0x10, -1);
    }
    return 1;
}
