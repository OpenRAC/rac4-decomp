#include "common.h"

typedef struct { s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38, f3C; } T16;
typedef struct { s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38; } T15;
typedef struct { s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34; } T14;

typedef s32 (*Fn)();

typedef struct {
    u8 p0[0x24];
    void (*f24)(void *, s32, s32);
    u8 p28[0x88 - 0x28];
    Fn f88;
    u8 p8C[4];
    Fn f90;
    u8 p94[0x10];
    Fn fA4;
    Fn fA8;
    u8 pAC[0x80];
    s32 (*f12C)(void *, s32, ...);
} Type2;

typedef struct {
    u8 p0[0x58];
    Type2 *f58;
} Type3;

typedef struct {
    u8 p0[0xB8];
    s32 w[0x20];
    Type3 *f138;
} Type1;

extern u8 D_00220A60;

/* Builds the record for the current mode of the object held at 0xBC and hands it to the method at 0x12C of the object at 0x138. */
void func_L00_0072E620(Type1 *arg0) {
    Type3 *o;
    Type3 *t;
    s32 mode;
    s32 s3;
    s32 s4;

    mode = ((Type3 *)arg0->w[1])->f58->fA8((Type3 *)arg0->w[1]);
    s3 = arg0->f138->f58->fA8(arg0->f138);
    s4 = arg0->f138->f58->f90(arg0->f138);
    if (mode == 0) {
        arg0->f138->f58->f12C(arg0->f138, 0x10, (T16){
            arg0->w[0], arg0->w[1], arg0->w[2], arg0->w[3], arg0->w[5], arg0->w[6], arg0->w[7], arg0->w[8], arg0->w[9], arg0->w[10], arg0->w[11], arg0->w[12], arg0->w[13], arg0->w[14], arg0->w[15], arg0->w[16]
        });
    } else if (mode == 1) {
        arg0->f138->f58->f12C(arg0->f138, 0x10, (T16){
            arg0->w[0], arg0->w[1], arg0->w[2], arg0->w[3], arg0->w[5], arg0->w[6], arg0->w[7], arg0->w[8], arg0->w[9], arg0->w[10], arg0->w[4], arg0->w[24], arg0->w[25], arg0->w[26], arg0->w[27], arg0->w[28]
        });
        if (D_00220A60 != 0) {
            t = (Type3 *)arg0->w[26];
            t->f58->f24(t, 3, 0);
        }
    } else if (mode == 2) {
        o = arg0->f138;
        o->f58->f12C(o, 0xE, (T14){
            arg0->w[0], arg0->w[1], arg0->w[2], arg0->w[3], arg0->w[5], arg0->w[6], arg0->w[7], arg0->w[8], arg0->w[9], arg0->w[10], arg0->w[4], arg0->w[29], arg0->w[30], arg0->w[31]
        });
    } else if (mode == 3) {
        o = arg0->f138;
        o->f58->f12C(o, 0xF, (T15){
            arg0->w[0], arg0->w[1], arg0->w[2], arg0->w[3], arg0->w[5], arg0->w[6], arg0->w[7], arg0->w[8], arg0->w[9], arg0->w[10], arg0->w[4], arg0->w[20], arg0->w[21], arg0->w[22], arg0->w[23]
        });
    } else if (mode == 4) {
        o = arg0->f138;
        o->f58->f12C(o, 0xE, (T14){
            arg0->w[0], arg0->w[1], arg0->w[2], arg0->w[3], arg0->w[5], arg0->w[6], arg0->w[7], arg0->w[8], arg0->w[9], arg0->w[10], arg0->w[4], arg0->w[17], arg0->w[18], arg0->w[19]
        });
        if (D_00220A60 != 0) {
            t = (Type3 *)arg0->w[19];
            t->f58->f24(t, 3, 0);
        }
    }
    arg0->f138->f58->fA4(arg0->f138, s3);
    arg0->f138->f58->f88(arg0->f138, s4);
}
