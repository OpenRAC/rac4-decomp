#include "common.h"

typedef union {
    s32 i;
    u8 b;
} Chan;

typedef struct {
    u8 pad0[0x228];
    f32 f228;
    f32 f22C;
    u8 pad230[0x238 - 0x230];
    f32 f238;
    f32 f23C;
    u8 pad240[0x250 - 0x240];
    Chan r;
    Chan g;
    Chan b;
} Fog;

typedef struct {
    u8 pad0[7];
    u8 f07;
} Type2;

typedef struct {
    s32 f00[0x24];
    s32 f90[132];
} Type3;

extern Fog D_00237340;
extern u8 D_0022132C;
extern u8 D_0022132D;
extern u8 D_0022132E;
extern f32 D_00221330;
extern f32 D_00221334;
extern f32 D_00221338;
extern f32 D_0022133C;
extern Type2 D_002069D0[];
extern Type3 D_001D2280[];
extern s32 D_0021EE54;
extern s32 D_002213E0;
extern s32 D_0021DE98;
extern s32 D_0022140C;
extern s32 D_0021DAA0;
extern u8 D_0023AD00[];

extern s32 func_004F55C0(void);
extern s32 func_00449B28(s32, s32);
extern void func_00161D00(void);
extern void func_0015ADC8(void);
extern void func_00126E20(s32);
extern void func_00159608(s32, s32, s32, s32, s32);
extern void func_00159138(void);
extern s32 func_00157FA8(void);
extern void func_004E3300(void);
extern void func_00489E20(void);
extern void func_001585A8(s32);
extern void func_00158578(void);
extern void func_00459BF0(s32, s32, s32);
extern void func_00159AE0(s32, void *);
extern s32 func_00138D70(s32);
extern void func_00466B58(void);
extern void func_004653A0(void);
extern s32 func_00463F08(void);
extern s32 func_00159498(s32);
extern void func_004E9020(void);

void func_004E3548(void) {
    s32 i;

    if (func_004F55C0() == 0) {
        if (D_002213E0 != 0) {
            func_00449B28(5, 0);
        }
        D_0021DE98 = D_002213E0;
        D_0021DAA0 = 0;
        if (D_0021EE54 == 1) {
            func_00161D00();
            func_0015ADC8();
        }
        func_00126E20(0);
        func_00159608(2, 0, 0, 0, 0);
        func_00159138();
        func_00157FA8();
        func_004E3300();
        func_00489E20();
        D_002069D0[0].f07 = 1;
        for (i = 0; i < 132; i++) {
            if (D_001D2280[0].f90[i]) {
                func_001585A8(D_001D2280[0].f90[i]);
                func_00158578();
                D_0022140C = 0;
                D_001D2280[0].f90[i] = 0;
            }
        }
        D_00237340.b.i = 16;
        D_00237340.r.i = 0;
        D_00237340.g.i = 0;
        D_00237340.f228 = 0.0f;
        D_00237340.f22C = 524288.0f;
        D_00237340.f238 = 255.0f;
        D_00237340.f23C = 128.0f;
        D_0022132C = D_00237340.r.b;
        D_0022132D = D_00237340.g.b;
        D_0022132E = D_00237340.b.b;
        D_00221330 = D_00237340.f228;
        D_00221334 = 524288.0f;
        D_00221338 = 255.0f;
        D_0022133C = 128.0f;
        func_00459BF0(0, 0, 0);
        func_00159AE0(D_0021DE98, D_0023AD00);
        D_002069D0[0].f07 = 1;
        do {
            func_00126E20(0);
            func_00138D70(0);
            func_00466B58();
            func_004653A0();
            if (D_0021EE54 == 1) {
                func_00161D00();
                func_0015ADC8();
            }
        } while (func_00463F08() == 0);
        func_00126E20(0);
        func_00138D70(0);
        func_00466B58();
        func_004653A0();
        if (D_0021EE54 == 1) {
            func_00161D00();
            func_0015ADC8();
        }
        while (func_00157FA8() != 0) {
        }
        func_00158578();
        func_00159498(0);
        func_00159498(0);
        D_002069D0[0].f07 = 0;
        func_004E9020();
    }
    if (D_0021EE54 == 1) {
        func_00161D00();
        func_0015ADC8();
    }
}
