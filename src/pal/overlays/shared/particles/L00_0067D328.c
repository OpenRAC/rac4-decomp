#include "common.h"

extern u16 D_00110920[];
extern s32 D_00110930[];
extern u16 D_00116200[];
extern s32 D_00116210[];
extern u16 D_00117B40[];
extern s32 D_00117B50[];
extern s32 D_002223D8;
s32 D_002200B0 = 0;
extern void func_004E7878(s32 word_a, s32 tag);

/* For a new mode 6, 10 or 11: pass its block and u16 tag to func_004E7878, keep the old mode in D_002200B0. */
void func_L00_0067D328(s32 mode) {
    if (D_002223D8 == mode) {
        return;
    }
    switch (mode) {
    case 6:
        func_004E7878((s32)D_00110930, D_00110920[0]);
        break;
    case 10:
        func_004E7878((s32)D_00116210, D_00116200[0]);
        break;
    case 11:
        func_004E7878((s32)D_00117B50, D_00117B40[0]);
        break;
    default:
        return;
    }
    D_002200B0 = D_002223D8;
    D_002223D8 = mode;
}
