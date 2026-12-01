#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
typedef struct Type3 Type3;

struct Type3 {
    s32 f0;
    s32 f4;
    s32 f8;
};

struct Type1 {
    u8 f0[0x34];
    u16 f34;
    u8 f36[0x62];
    s32 f98;
    u8 f9C[0x10];
    Type2 *fAC;
};

struct Type2 {
    u8 f0[0x50];
    s32 f50;
    u8 f54[0x29C];
    Type3 f2F0;
    u8 f2FC[0x14];
    s32 f310;
    u8 f314[0x34];
    Type1 *f348;
};

extern void func_L00_0066CCE8(void *, s32);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern s32 D_00220630;
extern s32 D_00172378[];

/* Reset this object's state and enter state 7. */
void func_L01_004D2FD8(Type1 *arg0) {
    Type2 *s0 = arg0->fAC;
    Type3 *s2 = &s0->f2F0;

    arg0->f98 = 0;
    arg0->f34 = (arg0->f34 | 0x41) & 0xEFFF;
    func_L00_0066CCE8(arg0, 1);
    if (s0->f348 != 0) {
        s0->f348->f34 |= 0x41;
        s0->f348->f34 &= 0xEFFF;
        s0->f348->f98 = 0;
        func_L00_0066CCE8(s0->f348, 1);
    }
    s2->f4 = 1;
    s2->f8 = D_00172378[0];
    s0->f310 = 0;
    s0->f50 = 0;
    s0->f2F0.f0 = D_00220630;
    func_L01_00591BD8((u8 *)arg0, 7, -1);
}
