/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern char D_0019DC20[];
extern void func_01F0C090(char *, s32);

typedef struct Type1 {
    char _p0[0xB8];
    s32 fB8;
    char _pB8[0x8];
    s32 fC4;
    char _pC4[0x4];
    s32 *fCC;
    char _pCC[0x14];
    s32 fE4;
    s32 fE8;
} Type1;

s32 func_01F02B38(Type1 *arg0, s32 *arg1) {
    if (arg0->fCC == 0) {
        func_01F0C090(D_0019DC20, 0x597);
    }
    if (arg0->fE8 < 0 || arg0->fE8 >= arg0->fB8) {
        func_01F0C090(D_0019DC20, 0x598);
    }
    if (arg0->fE4 < -1 || arg0->fE4 >= arg0->fC4) {
        func_01F0C090(D_0019DC20, 0x599);
    }
    if (arg0->fE4 != -1) {
        *arg1 = arg0->fCC[arg0->fE4] + arg0->fE8 * 0x18;
    } else {
        *arg1 = 0;
    }
    return 1;
}
