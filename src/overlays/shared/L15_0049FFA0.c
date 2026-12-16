/* cflags: -O2 -G8 -mno-split-addresses */
#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x50];
    f32 f50;
    u8 pad54[0xF0 - 0x54];
    u8 fF0;
} Inner_49FFA0;

typedef struct {
    u8 pad0[0x10];
    u128 f10;
    u8 pad20[0x50];
    f32 f70;
    u8 pad74[0xAC - 0x74];
    Inner_49FFA0 *fAC;
} Arg_49FFA0;

extern u128 D_002224D0;

void func_0057CA68(Arg_49FFA0 *);
void func_00556728(Arg_49FFA0 *, s32 *, s32 *);
s32 func_003CB918(
    u128, s32, s32, s32, s32, s32, s32, s32,
    f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, u128
);
void func_0056EE20(
    Arg_49FFA0 *, s32, u128,
    f32, f32, f32, f32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32
);
void func_0056EDB8(Arg_49FFA0 *);
void func_005F4F60(s32, s32, Arg_49FFA0 *);
void func_00556320(Arg_49FFA0 *);
void func_00565BD0(Arg_49FFA0 *, s32);
void func_0056A5E8(Arg_49FFA0 *, void *, s32, f32, f32);

void func_L15_0049FFA0(Arg_49FFA0 *arg0) {
    Inner_49FFA0 *s1;
    s1 = arg0->fAC;
    func_0057CA68(arg0);
    if (s1->f50 <= 0.0f) {
        s32 spB0;
        s32 spB4;
        func_00556728(arg0, &spB0, &spB4);
        func_003CB918(
            arg0->f10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0,
            arg0->f70 * 8.0f, 0.0f, 0.0f, 2.0f,
            0, 0, 0, 0, 0, 0, 0x00080800, 0,
            0x00388EF7, 0x63F7, 0x00407FFF, 0x20FF,
            0x8FFF, 0x003064FF, 0x7F60A0FF, 0x280000FF,
            0x003064FF, 0, 0, 0, D_002224D0
        );
        func_0056EE20(
            arg0, spB0, 0, 3.0f, 6.0f, 3.0f,
            6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0xFF,
            0xB4, 0, 0, 0x23, 0, 3,
            0, 0
        );
        func_0056EDB8(arg0);
        func_005F4F60(0, 0, arg0);
        func_00556320(arg0);
    } else {
        func_00565BD0(arg0, 0);
        func_0056A5E8(arg0, &s1->fF0, 0, 0.03f, 0.3f);
    }
}
