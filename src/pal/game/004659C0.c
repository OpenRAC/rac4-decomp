#include "common.h"

typedef struct {
    u8 pad0[0x8];
    s32 f8;
    s32 fC;
    u8 pad10[0x8];
    s16 f18;
    u8 pad1A[0x6];
    s32 f20;
    u8 pad24[0x1C4 - 0x24];
    s32 f1C4;
    u8 pad1C8[0x4];
    s32 f1CC;
    s32 f1D0;
    s32 f1D4;
} State;

extern State D_001719C8;
extern void func_00465338(s32 state);
extern void func_00466640(s32);

void func_004659C0(void) {
    if (D_001719C8.f1C4 == 2 && D_001719C8.f1CC < 0) {
        if (D_001719C8.f1D4 != 0) {
            func_00466640(0);
            func_00465338(0xE);
        } else if (D_001719C8.f8 != 2) {
            func_00465338(4);
        } else if (D_001719C8.f18 == -2) {
            if (D_001719C8.fC + D_001719C8.f20 < 400) {
                func_00465338(0x15);
            } else {
                func_00465338(0xE);
            }
        } else if (D_001719C8.f18 >= -1) {
            func_00465338(0x12);
        }
    }
}
