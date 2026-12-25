#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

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
    u8 pad2B2[0x12];
    f32 f2C4;
    u8 pad2C8[0x80];
    f32 f348;
    s32 f34C;
    u8 f350;
    u8 f351;
    u8 pad352[0xA];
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
    f32 f498;
    s16 f49C;
    s16 f49E;
    u8 pad4A0[0x1C];
    u8 f4BC;
    u8 pad4BD[3];
    vu0_q f4C0;
} Vars4C2ED8;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x15];
    u16 f36;
    u8 pad38[0x2C];
    u8 f64;
    u8 pad65[0xF];
    u16 f74;
    u8 pad76[0x36];
    Vars4C2ED8 *fAC;
} Moby4C2ED8;

extern s32 D_0021E824;
extern s32 D_0021E828;
extern u8 D_0039F1C8[];

extern void func_00484098(Moby4C2ED8 *);
extern void func_00488870(Moby4C2ED8 *, f32, f32, f32, f32);
extern void func_004888E0(Moby4C2ED8 *, f32, f32, f32, f32, f32, f32, f32);
extern void func_00488980(Moby4C2ED8 *, f32, f32, f32);
extern void func_004844E0(Moby4C2ED8 *, void *, s32);
extern void func_L01_005BAEC0(void *, vu0_q *, u32, f32, f32);
extern void func_0047BC38(Moby4C2ED8 *, s32);
extern void func_L01_005B0B70(Moby4C2ED8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0056E7F8(Moby4C2ED8 *);
extern void func_L01_005A8928(Moby4C2ED8 *);
extern void moby_set_state(Moby4C2ED8 *, s32, s32);
extern void moby_pool_release(Moby4C2ED8 *);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);

static inline s32 get_mask(s32 a, s32 b) { return a | (b << 5); }
/* On state 0, sets up this enemy: motion, health, damage defaults, a random collision mask and
   its starting state. Returns 1 when it did, else 0. */
s32 func_L01_004C2ED8(Moby4C2ED8 *moby) {
    Vars4C2ED8 *pvars;
    s32 s0;
    s32 v0;

    if (moby->f20 != 0) {
        return 0;
    }

    pvars = moby->fAC;
    if (D_0021E824 == 0 && D_0021E828 == 1) {
        moby->f64 = 0;
    }

    func_00484098(moby);
    func_00488870(moby, 1.0f, 0.4f, 1.0f, 2.0f);
    func_004888E0(moby, 0.004166667f, 0.004166667f, 1.0f / 60.0f, 0.050000004f, 0.0f, 0.0f, 0.0f);
    func_00488980(moby, 0.0069813174f, 0.0069813174f, 0.20943953f);
    func_004844E0(moby, D_0039F1C8, 0);

    pvars->f104 = 1.25f;
    pvars->fF0 |= 0x102;
    pvars->f100 = 0.75f;
    pvars->f114 = 15.0f;
    func_L01_005BAEC0(&pvars->f3E0, &moby->f10, 0x8000, 1.0f, 4.0f);
    pvars->f6A = 1;
    pvars->f6C = 3;
    func_0047BC38(moby, 8);

    pvars->f378 = 0x14;
    pvars->f37A = 0xE;
    pvars->f37E = 0;
    pvars->f35C = 0.3f;
    pvars->f34C = (pvars->f34C < 2) ? 7 : pvars->f34C;
    pvars->f348 = (f32)pvars->f34C;
    pvars->f350 = (pvars->f350 != 0) ? pvars->f350 : 0xA;
    pvars->f351 = (pvars->f351 != 0) ? pvars->f351 : 3;

    func_L01_005B0B70(moby, 8, -1, 2, 4, 0xFFFF, 0xFFFF, -1, -1);
    pvars->f2B1 = 1;
    pvars->f2C4 = 1.0f;
    pvars->fE8 = 4;
    pvars->fE4 = 1.5f;
    pvars->fE0 = 0;
    moby->f36 |= 0x10;

    if (pvars->f460 != 0) {
        func_L01_0056E7F8(moby);
        if (pvars->f461 == 0) {
            func_L01_005A8928(moby);
            moby_set_state(moby, 9, -1);
        } else {
            moby_set_state(moby, 0xA, -1);
        }
    } else {
        func_L01_0056E7F8(moby);
        moby_pool_release(moby);
        func_L01_005A8928(moby);
        moby_set_state(moby, 0xB, -1);
    }

    pvars->f4C0 = moby->f10;
    pvars->f494 = (pvars->f494 != -1.0f) ? pvars->f494 : rand_range_signed(10.0f, 30.0f);
    pvars->f4BC = 1;
    pvars->f498 = rand_range(0.7f, 1.3f);

    s0 = rand_int(0, 4);
    v0 = rand_int(0, 3);
    *(s32 *)&pvars->f49C = (1 << s0) | (1 << (v0 + 0x10));

    if (rand_range(0.0f, 1.0f) < 0.1f) {
        *(s32 *)&pvars->f49C = (s32)pvars->f49E << 16;
    }
    moby->f74 |= get_mask(pvars->f49C, pvars->f49E);
    return 1;
}
