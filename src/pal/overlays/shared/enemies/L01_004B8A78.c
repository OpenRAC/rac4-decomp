#include "common.h"

// Reset pvar+0x5E4 to 50 and +0x5EA to -1, then send event 6 (pvar+0x60D set) or 0x17.

typedef struct Type2 {
    char _p0[0x5E4];
    s16 f5E4;
    char _p5E6[0x5EA - 0x5E6];
    s16 attack;
    char _p5EC[0x60D - 0x5EC];
    u8 f60D;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
} Type1;

extern void func_00474368(Type1 *arg0, s32 arg1, s32 arg2);

void func_L01_004B8A78(Type1 *moby) {
    Type2 *vars = moby->vars;

    vars->f5E4 = 50;
    vars->attack = -1;
    if (vars->f60D != 0) {
        func_00474368(moby, 6, -1);
    } else {
        func_00474368(moby, 0x17, -1);
    }
}
