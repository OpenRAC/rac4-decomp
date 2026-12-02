/* Not matching yet: BYTES 25/512 (tools/try_func.py func_01F0B1D0 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xC8];
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
};

void func_01F0C090(char *, s32);
void *func_01EEE39C(void);
extern s32 D_0019E698[];
extern char D_0019E6C8[];

void func_01F0B1D0(Type1 *arg0, s32 arg1) {
    s32 s2;
    s32 a2;
    s32 v1;

    if (arg0->fD0 < arg0->fD4) {
        func_01F0C090((char *)D_0019E698, 0x141);
    }
    if (arg0->fD0 >= (arg0->fD4 + arg0->fC8)) {
        func_01F0C090((char *)D_0019E698, 0x142);
    }
    v1 = arg0->fCC;
    if (v1 != 0) {
        s2 = arg0->fD0;
        a2 = arg0->fD4;
        switch (arg1) {
        case -1:
            if (s2 == arg1) {
                arg0->fD0 = v1 - 1;
            } else {
                s32 hi = (s2 + arg1 + v1) % v1;
                arg0->fD0 = hi;
                if (hi < a2) {
                    arg0->fD4 = hi;
                } else {
                    s32 c8 = arg0->fC8;
                    if (hi >= a2 + c8) {
                        arg0->fD4 = a2 + (v1 - c8);
                    }
                }
            }
            break;
        case 1:
            if (s2 == -1) {
                arg0->fD0 = 0;
            } else {
                s32 hi = (s2 + arg1 + v1) % v1;
                arg0->fD0 = hi;
                if (hi < a2) {
                    arg0->fD4 = hi;
                } else if (hi >= a2 + arg0->fC8) {
                    arg0->fD4 = a2 + arg1;
                }
            }
            break;
        }
        if (arg0->fD0 < arg0->fD4) {
            func_01F0C090((char *)D_0019E698, 0x175);
        }
        if (arg0->fD0 >= arg0->fCC) {
            func_01F0C090((char *)D_0019E698, 0x176);
        }
        if (arg0->fD0 >= (arg0->fD4 + arg0->fC8)) {
            func_01F0C090((char *)D_0019E698, 0x177);
        }
        if (s2 != arg0->fD0) {
            void *t = func_01EEE39C();
            (*(void (**)(void *, s32, void *))(*(u32 *)t + 0xC))(t, 5, D_0019E6C8);
        }
    }
}
