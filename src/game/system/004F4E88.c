#include "common.h"
#include "names/game.h"

extern s32 rand_below(s32 a0);
extern void func_004F4E58(void);

extern s32 D_1DFC40[];
extern u8 D_221F20[8];
extern s32 D_328950[];

s32 D_00220978 = 0;
s32 D_0022097C = 0;

/* Pick an unused random index from D_328950, resetting the used flags when all are taken. */
s32 func_004F4E88(void) {
    s32 i;
    s32 prev;
    s32 idx;

    for (i = 0; i < D_00220978; i++) {
        if (i != D_0022097C && D_221F20[i] == 0) {
            break;
        }
    }

    if (i == D_00220978) {
        func_004F4E58();
    }

    prev = D_1DFC40[5];
    do {
        idx = rand_below(D_00220978);
    } while (idx == prev || D_221F20[idx] != 0);

    D_221F20[idx] = 1;
    return D_328950[idx];
}
