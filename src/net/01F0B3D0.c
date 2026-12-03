/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xC0];
    s32 *fC0;
    s32 fC4;
    s32 fC8;
    s32 fCC;
};

extern void func_01F0C090(char *arg0, s32 arg1);
extern s32 D_0019E698[];

/* Finds the index of a value in the array, or -1. */
s32 func_01F0B3D0(Type1 *arg0, s32 arg1) {
    s32 i;

    if (arg0->fCC > arg0->fC4) {
        func_01F0C090((char *)D_0019E698, 0x180);
    }
    if (arg0->fC8 > arg0->fC4) {
        func_01F0C090((char *)D_0019E698, 0x181);
    }
    for (i = 0; i < arg0->fC4; i++) {
        if (arg0->fC0[i] == arg1) {
            return i;
        }
    }
    return -1;
}
