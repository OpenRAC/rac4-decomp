#include "common.h"

// Release the handle at pvar+0x74C with func_L01_0050AF48, or call func_L01_0050AED0 when there is none.

typedef struct Type2 {
    char _p0[0x74C];
    s32 pending_state;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

extern void func_L01_0050AF48(Type1 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_L01_0050AED0(Type1 *arg0, s32 arg1);

void func_L01_0050B5B8(Type1 *moby) {
    Type2 *vars = moby->fAC;

    if (vars->pending_state != -1) {
        func_L01_0050AF48(moby, vars->pending_state, -1, 0);
        vars->pending_state = -1;
    } else {
        func_L01_0050AED0(moby, -1);
    }
}
