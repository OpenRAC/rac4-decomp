/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 {
    char _p0[0xB4];
    s32 fB4;
    s32 fB8;
    char _pBC[0x30];
    s32 fEC;
    s32 *fF0;
} Type1;

extern void func_01F0C090(char *arg0, s32 arg1);
extern char D_0019DC20[];

/* Asserts arg1 is in range and the first fEC entries of fF0 are the identity, then fills entries fEC..fB4-1 with i + arg1 - fEC. */
void func_01F0331C(Type1 *arg0, s32 arg1) {
    s32 i;
    s32 v;

    if (arg1 < 0) {
        func_01F0C090(D_0019DC20, 0x6CB);
    }
    if (arg0->fB8 - arg0->fB4 + arg0->fEC < arg1) {
        func_01F0C090(D_0019DC20, 0x6CC);
    }
    if (arg0->fEC > 0) {
        for (i = 0; i < arg0->fEC; i++) {
            if (arg0->fF0[i] != i) {
                func_01F0C090(D_0019DC20, 0x6D2);
            }
        }
    }
    for (i = arg0->fEC; i < arg0->fB4; i++) {
        v = i + arg1;
        if (v - arg0->fEC >= arg0->fB8) {
            func_01F0C090(D_0019DC20, 0x6D8);
        }
        arg0->fF0[i] = v - arg0->fEC;
    }
}
