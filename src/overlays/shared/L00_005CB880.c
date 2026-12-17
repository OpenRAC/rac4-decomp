#include "common.h"

extern s32 D_001DFD1C[];
extern s32 D_0021DA34;
extern u8 D_00249350[];
extern u8 D_00249070[];
extern u8 D_0024CD70[];
extern u8 D_0024C5F0[];
extern u8 D_00331B00[];
extern u8 D_00331700[];
extern u8 D_0032A8E0[];
extern u8 D_0032A2E0[];
extern s32 D_0026B7E0[];
extern void func_001637F0(void);
extern void func_004E7520(void);
extern void func_0045F700(void);
extern void func_00453608(u8 *, s32, s32);
extern void func_00447A10(void);
extern void func_00447BA8(void);
extern void func_L00_005B2AF0(void);
extern void func_004E7638(void);
extern void func_L00_006088B8(void);
extern void func_004E8068(void);
extern void func_L00_005DEC30(void);
extern void func_L00_005DEDA8(void);
s32 D_gp_v = 0;

void func_L00_005CB880(void) {
    s32 i;
    s32 v;

    func_001637F0();
    func_004E7520();
    func_0045F700();
    v = D_001DFD1C[0];
    D_gp_v = v;
    D_0021DA34 = v;
    func_00453608(D_00249350, -1, 0x2800);
    func_00453608(D_00249070, -1, 0x1E0);
    func_00453608(D_0024CD70, -1, 0xF00);
    func_00453608(D_0024C5F0, 0, 0xF0);
    func_00453608(D_00331B00, -1, 0x800);
    func_00453608(D_00331700, 0, 0x80);
    func_00453608(D_0032A8E0, -1, 0x400);
    func_00453608(D_0032A2E0, 0, 0x40);
    func_00447A10();
    func_00447BA8();
    func_L00_005B2AF0();
    func_004E7638();
    func_L00_006088B8();
    func_004E8068();
    func_L00_005DEC30();
    func_L00_005DEDA8();
    for (i = 0x7F; i >= 0; i--) {
        D_0026B7E0[i] = 0;
    }
}
