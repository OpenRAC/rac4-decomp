/* cflags: -O2 -G8 -mno-split-addresses */
#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128 f10;
} Sub450_4F2288;

typedef struct {
    u8 pad0[0x440];
    u128 f440;
} Sub470_4F2288;

typedef struct {
    u8 pad0[0x280];
    f32 f280;
    s32 f284;
    u8 pad288[0x10];
    s32 f298;
    u8 pad29C[0x3A0 - 0x29C];
    u32 f3A0;
    u8 pad3A4[0x440 - 0x3A4];
    u128 f440;
    Sub450_4F2288 *f450;
    u8 pad454[0x470 - 0x454];
    Sub470_4F2288 *f470;
    u8 pad474[9];
    u8 f47D;
} Inner_4F2288;

typedef struct {
    u8 pad0[0xAC];
    Inner_4F2288 *fAC;
} Arg_4F2288;

extern u128 D_00222950;

s32 func_L05_004F32E0(Arg_4F2288 *);
f32 func_0058BD30(Arg_4F2288 *);
void func_0056A370(Arg_4F2288 *, s32, s32, u128, f32);
void func_00584A60(Arg_4F2288 *);
void func_0056D8F8(Arg_4F2288 *, s32);
void func_005FD330(s32, s32, Arg_4F2288 *, s32);
s32 func_003CB308(
    u128, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, u128
);
void func_L05_004F2560(Arg_4F2288 *);
void func_0057F180(Arg_4F2288 *, s32, s32);
s32 func_005786C0(Arg_4F2288 *);
u128 func_0056BA20(u128, u128, f32);

void func_L05_004F2288(Arg_4F2288 *arg0) {
    Inner_4F2288 *s0;
    if (func_L05_004F32E0(arg0) != 0) {
        return;
    }
    s0 = arg0->fAC;
    if (func_0058BD30(arg0) == 0.0f) {
        func_0056A370(arg0, s0->f298, 0x800, 0, (f32)s0->f284);
    }
    func_00584A60(arg0);
    func_0056D8F8(arg0, 0);
    {
        u64 flags = s0->f3A0;
        if (flags == 0x10001) {
            func_005FD330(1, 0, arg0, 0x2125);
        }
    }
    if (s0->f280 <= 0.0f) {
        func_003CB308(
            s0->f450->f10, 0, 0x19, 0x14, 1.0f, 0.0f, 0.0f, 2.0f,
            0x14, 0x14, 0x2D, 2,
            0, 1, 0, 0, 0, 0, 0x00080800, 0,
            0x00388EF7, 0x63F7, 0x00407FFF, 0x20FF,
            0x8FFF, 0x003064FF, 0x7F60A0FF, 0x280000FF,
            0x003064FF, 0, 0, 0, D_00222950
        );
        func_005FD330(2, 0, arg0, 0x2125);
        func_L05_004F2560(arg0);
    } else {
        func_0057F180(arg0, 5, -1);
        func_005786C0(arg0);
        if (s0->f47D == 0) {
            if (s0->f470 != NULL) {
                s0->f440 = s0->f470->f440;
                s0->f47D = 1;
            }
        } else if (s0->f470 != NULL) {
            s0->f440 = func_0056BA20(s0->f470->f440, s0->f440, 0.9f);
        }
    }
}
