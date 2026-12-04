#include "common.h"

typedef struct {
    u8 pad0[0x1CC];
    s32 f1CC;
    s32 f1D0;
} State;

extern s32 D_0021DB64;
extern State D_001719C8;
extern void func_00465338(s32 state);

void func_00465650(void) {
    D_001719C8.f1CC = -1;
    D_001719C8.f1D0 = -1;
    D_0021DB64 &= ~0x4000;
    func_00465338(6);
}
