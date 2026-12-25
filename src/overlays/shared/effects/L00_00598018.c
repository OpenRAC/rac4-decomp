#include "common.h"
#include "names/level_00.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 f11;
    u8 pad12[2];
    f32 f14;
    s32 f18;
} Type2;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
    u8 pad24[8];
    s32 f2C;
    u8 f30;
    u8 f31;
    u8 f32;
} Type3;

extern Type2 D_0022C690[];
extern Type3 scene_screen[];
extern s16 D_001DFC4A[];
extern void func_L00_00596C30(s32, s32, s32, u8, s32, s32, s32);
extern void func_L00_005972F8(s32, s32, s32, u8);
extern void func_L00_00599350(void);
s32 D_0021E214 = 0;
s32 D_0021E274 = 0;

// Resets the request record, sets the pad bytes, then reissues the pending request.
void func_L00_00598018(void) {
    D_0022C690[0].f14 = 1.0f;
    D_0022C690[0].f0 = 0;
    D_0022C690[0].f4 = 0;
    D_0022C690[0].f8 = 0;
    D_0022C690[0].fC = 0;
    D_0022C690[0].f10 = 0;
    D_0022C690[0].f11 = 0;
    D_0022C690[0].f18 = 1;
    scene_screen[0].f20 = D_0021E214;
    scene_screen[0].f2C = 1;
    if (D_0021E274 != 0) {
        scene_screen[0].f30 = 9;
        scene_screen[0].f31 = 1;
        scene_screen[0].f32 = 1;
    } else {
        scene_screen[0].f30 = 0;
        scene_screen[0].f31 = 0;
        scene_screen[0].f32 = 0;
    }
    if (D_001DFC4A[0] != 0) {
        func_L00_00599350();
    }
    if (D_0022C690[0].f0 != 0) {
        func_L00_00596C30(D_0022C690[0].f0, D_0022C690[0].f8, D_0022C690[0].fC,
            D_0022C690[0].f10, 0, 1, 0);
    } else if (D_0022C690[0].f4 != 0) {
        func_L00_005972F8(D_0022C690[0].f4, D_0022C690[0].f8, D_0022C690[0].fC,
            D_0022C690[0].f10);
    }
}
