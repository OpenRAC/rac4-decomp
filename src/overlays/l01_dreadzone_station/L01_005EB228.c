#include "common.h"

typedef struct Type1 {
    s32 f00[3];
    s32 f0C;
    s32 f10;
    u8 pad[0xB8 - 0x14];
} Type1;
extern Type1 D_00330148[];

void func_L01_005EB228(s32 idx, s32 val) {
    D_00330148[idx].f0C = val;
    D_00330148[idx].f10 = 0;
}
