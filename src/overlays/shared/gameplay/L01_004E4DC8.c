#include "common.h"

typedef struct Inner {
    char pad0[0xF4];
    u8 active;
} Inner;

typedef struct Outer {
    char pad0[0xAC];
    Inner *fAC;
} Outer;

extern void func_L01_00591BD8(void *a, s32 b, s32 c);

/* Deactivates the target: clears the flag at pvars+0xF4 and returns to state 1. */
void func_L01_004E4DC8(Outer *moby) {
    moby->fAC->active = 0;
    func_L01_00591BD8(moby, 1, -1);
}
