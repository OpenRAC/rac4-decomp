#include "common.h"

typedef struct {
    u8 pad0[7];
    u8 f7;
    u8 pad8[8];
} Flag206948;

typedef struct {
    u8 pad0[0x90];
    s32 f90[0x84];
} Table1D2200;

typedef struct {
    u8 pad0[0x228];
    f32 f228;
    f32 f22C;
    u8 pad230[8];
    f32 f238;
    f32 f23C;
    u8 pad240[0x10];
    s32 f250;
    s32 f254;
    s32 f258;
} Fog237240;

typedef struct {
    u8 pad0[0x1C4];
    s32 f1C4;
    u8 pad1C8[4];
    s32 f1CC;
} State171948;

extern s32 D_0021EDD4;
extern s32 D_002212E0;
extern s32 D_0021DE10;
extern s32 D_0021DA20;
extern Flag206948 D_00206948;
extern Table1D2200 D_001D2200;
extern s32 D_0022130C;
extern Fog237240 D_00237240;
extern u8 D_0022122C;
extern u8 D_0022122D;
extern u8 D_0022122E;
extern f32 D_00221230;
extern f32 D_00221234;
extern f32 D_00221238;
extern f32 D_0022123C;
extern u8 D_0023AC00[];
extern State171948 D_00171948;

extern s32 func_004F4558(void);
extern void func_004494E8(s32, s32);
extern void func_00161CF0(void);
extern void func_0015ADA8(void);
extern void func_00126E20(s32);
extern void func_001595F8(s32, s32, s32, s32, s32);
extern void func_00159128(void);
extern s32 func_00157F98(void);
extern void func_004E23A0(void);
extern void func_00489368(void);
extern void func_00158598(s32);
extern void func_00158568(void);
extern void func_004593D8(s32, s32, s32);
extern void func_00159AB0(s32, u8 *);
extern void func_00138D70(s32);
extern void func_00466310(void);
extern void func_00464B60(void);
extern s32 func_004636C8(void);
extern s32 func_00159488(s32);
extern void func_004E80F8(void);

void func_004E25E8(void) {
    if (func_004F4558() == 0) {
        s32 i;
        if (D_002212E0 != 0) {
            func_004494E8(6, 0);
        }
        D_0021DE10 = D_002212E0;
        D_0021DA20 = 0;
        if (D_0021EDD4 == 1) {
            func_00161CF0();
            func_0015ADA8();
        }
        func_00126E20(0);
        func_001595F8(2, 0, 0, 0, 0);
        func_00159128();
        func_00157F98();
        func_004E23A0();
        func_00489368();
        D_00206948.f7 = 1;
        for (i = 0; i < 0x84; i++) {
            if (D_001D2200.f90[i] != 0) {
                func_00158598(D_001D2200.f90[i]);
                func_00158568();
                D_0022130C = 0;
                D_001D2200.f90[i] = 0;
            }
        }
        D_00237240.f250 = 0;
        D_00237240.f254 = 0;
        D_00237240.f258 = 0x10;
        D_00237240.f228 = 0.0f;
        D_00237240.f22C = 524288.0f;
        D_00237240.f238 = 255.0f;
        D_00237240.f23C = 128.0f;
        D_0022122C = D_00237240.f250;
        D_0022122D = D_00237240.f254;
        D_0022122E = D_00237240.f258;
        D_00221230 = D_00237240.f228;
        D_00221234 = 524288.0f;
        D_00221238 = 255.0f;
        D_0022123C = 128.0f;
        func_004593D8(0, 0, 0);
        func_00159AB0(D_0021DE10, D_0023AC00);
        D_00206948.f7 = 1;
        do {
            func_00126E20(0);
            func_00138D70(0);
            func_00466310();
            func_00464B60();
            if (D_0021EDD4 == 1) {
                func_00161CF0();
                func_0015ADA8();
            }
        } while (func_004636C8() == 0);
        while (D_00171948.f1C4 != 2 || D_00171948.f1CC >= 0) {
            func_00126E20(0);
            func_00138D70(0);
            func_00466310();
            func_00464B60();
            if (D_0021EDD4 == 1) {
                func_00161CF0();
                func_0015ADA8();
            }
        }
        while (func_00157F98() != 0) {
        }
        func_00158568();
        func_00159488(0);
        func_00159488(0);
        D_00206948.f7 = 0;
        func_004E80F8();
    }
    if (D_0021EDD4 == 1) {
        func_00161CF0();
        func_0015ADA8();
    }
}
