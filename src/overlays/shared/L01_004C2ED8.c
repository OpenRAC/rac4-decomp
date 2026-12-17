#include "common.h"
#include "vu0.h"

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
extern void func_00473A88(Moby4C2ED8 *, s32, s32);
extern void func_L01_00588B08(Moby4C2ED8 *);
extern f32 func_00472630(f32, f32);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);

static inline s32 get_mask(s32 a, s32 b) { return a | (b << 5); }
s32 func_L01_004C2ED8(Moby4C2ED8 *arg0) {
    Vars4C2ED8 *s1;
    s32 s0;
    s32 v0;

    if (arg0->f20 != 0) {
        return 0;
    }

    s1 = arg0->fAC;
    if (D_0021E824 == 0 && D_0021E828 == 1) {
        arg0->f64 = 0;
    }

    func_00484098(arg0);
    func_00488870(arg0, 1.0f, 0.4f, 1.0f, 2.0f);
    func_004888E0(arg0, 0.004166667f, 0.004166667f, 1.0f / 60.0f, 0.050000004f, 0.0f, 0.0f, 0.0f);
    func_00488980(arg0, 0.0069813174f, 0.0069813174f, 0.20943953f);
    func_004844E0(arg0, D_0039F1C8, 0);

    s1->f104 = 1.25f;
    s1->fF0 |= 0x102;
    s1->f100 = 0.75f;
    s1->f114 = 15.0f;
    func_L01_005BAEC0(&s1->f3E0, &arg0->f10, 0x8000, 1.0f, 4.0f);
    s1->f6A = 1;
    s1->f6C = 3;
    func_0047BC38(arg0, 8);

    s1->f378 = 0x14;
    s1->f37A = 0xE;
    s1->f37E = 0;
    s1->f35C = 0.3f;
    s1->f34C = (s1->f34C < 2) ? 7 : s1->f34C;
    s1->f348 = (f32)s1->f34C;
    s1->f350 = (s1->f350 != 0) ? s1->f350 : 0xA;
    s1->f351 = (s1->f351 != 0) ? s1->f351 : 3;

    func_L01_005B0B70(arg0, 8, -1, 2, 4, 0xFFFF, 0xFFFF, -1, -1);
    s1->f2B1 = 1;
    s1->f2C4 = 1.0f;
    s1->fE8 = 4;
    s1->fE4 = 1.5f;
    s1->fE0 = 0;
    arg0->f36 |= 0x10;

    if (s1->f460 != 0) {
        func_L01_0056E7F8(arg0);
        if (s1->f461 == 0) {
            func_L01_005A8928(arg0);
            func_00473A88(arg0, 9, -1);
        } else {
            func_00473A88(arg0, 0xA, -1);
        }
    } else {
        func_L01_0056E7F8(arg0);
        func_L01_00588B08(arg0);
        func_L01_005A8928(arg0);
        func_00473A88(arg0, 0xB, -1);
    }

    s1->f4C0 = arg0->f10;
    s1->f494 = (s1->f494 != -1.0f) ? s1->f494 : func_00472630(10.0f, 30.0f);
    s1->f4BC = 1;
    s1->f498 = func_004725D8(0.7f, 1.3f);

    s0 = func_00472590(0, 4);
    v0 = func_00472590(0, 3);
    *(s32 *)&s1->f49C = (1 << s0) | (1 << (v0 + 0x10));

    if (func_004725D8(0.0f, 1.0f) < 0.1f) {
        *(s32 *)&s1->f49C = (s32)s1->f49E << 16;
    }
    arg0->f74 |= get_mask(s1->f49C, s1->f49E);
    return 1;
}
