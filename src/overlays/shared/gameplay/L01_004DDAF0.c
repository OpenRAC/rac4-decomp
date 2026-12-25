#include "common.h"

// When pvar+0x5AA is set, clear it and send event 1.

typedef struct Type2 {
    char _p0[0x5AA];
    u8 disabled;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

extern void func_L01_00591BD8(Type1 *arg0, s32 arg1, s32 arg2);

/* Re-enables a disabled emitter: clears the flag at pvars+0x5AA and returns it to state 1. */
void func_L01_004DDAF0(Type1 *moby) {
    Type2 *vars = moby->fAC;

    if (vars->disabled != 0) {
        vars->disabled = 0;
        func_L01_00591BD8(moby, 1, -1);
    }
}
