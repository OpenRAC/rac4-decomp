#include "common.h"

extern s32 D_0030E9DC[];
extern s32 D_001719C8[][8];
s32 D_0021FACC = 0;
extern void func_004CB038(s32, s32);

void func_004CBF90(s32 arg0)
{
    if (arg0 != 0) {
        D_0021FACC = D_001719C8[D_0030E9DC[0]][19];
        func_004CB038(2, 0);
    } else {
        func_004CB038(1, 0);
    }
}
