#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[0x20 - 0x18];
} Entry1719C8;

typedef struct {
    u8 pad0[0x18];
    s16 f18;
    u8 pad1A[0x20 - 0x1A];
    Entry1719C8 e[13];
    u8 pad1C0[0x1C4 - 0x1C0];
    s32 f1C4;
    u8 pad1C8[4];
    s32 f1CC;
} Type1719C8;

extern Type1719C8 D_001719C8;
extern s32 D_0021EE54;
extern s32 D_0021DB5C;
extern s32 D_0021DB64;
s32 D_0021F1EC = 0;
void (*D_0021F1D8)(void) = 0;

void func_00465338(s32 a0);

void func_00465C98(void) {
    if (D_001719C8.f1C4 == 2 && D_001719C8.f1CC < 0) {
        s32 flag = 0;
        if ((D_0021EE54 == 0 && D_001719C8.e[D_0021F1EC].f14 == -1) || D_0021DB5C != 0 ||
            (D_0021DB64 & 0x4000)) {
            flag = 1;
        }
        if (flag) {
            D_0021DB64 &= ~0x4000;
            if (D_0021F1D8 != 0) {
                D_0021F1D8();
                D_0021F1D8 = 0;
            }
            D_001719C8.f18 = D_0021F1EC;
            func_00465338(0x19);
        } else {
            func_00465338(0x1F);
        }
    }
}
