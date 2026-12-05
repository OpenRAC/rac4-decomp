/* Not matching yet: SIZE ours 292 / retail 232 (tools/try_func.py func_004F4E88 --diff). Not part of the build. */
#include "common.h"

extern s32 func_00472560(s32 a0);
extern void func_004F4E58(void);
extern u32 D_1DFC40[];
extern u8 D_221F20[];
extern s32 D_328950[];

s32 D_00220978 = 0;
s32 D_0022097C = 0;

s32 func_004F4E88(void) {
    s32 n;
    s32 i;
    s32 j;
    s32 old;
    s32 v;

    n = D_00220978;
    i = 0;
    if (n > 0) {
        j = D_0022097C;
        if (j != 0 && D_221F20[0] == 0) {
            goto end;
        }
        i++;
        while (i < n) {
            if (i != j && D_221F20[i] == 0) {
                break;
            }
            i++;
        }
    }
end:
    if (i == n) {
        func_004F4E58();
    }
    old = D_1DFC40[5];
    do {
        v = func_00472560(D_00220978);
    } while (v == old || D_221F20[v] != 0);
    D_221F20[v] = 1;
    return D_328950[v];
}
