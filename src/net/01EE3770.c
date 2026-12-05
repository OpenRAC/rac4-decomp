/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_0011A8A0(void *, const u8 *);
extern s32 func_0011AB04(u8 *);
extern s32 *func_01EE3570(void *, s32);
extern s32 *func_01EE3DB0(s32, s32);

// Finds the node keyed by arg1 in list arg0 (creating it if missing); with a string in arg2 it stores a copy, otherwise it unlinks the node.
s32 *func_01EE3770(s32 *arg0, void *arg1, u8 *arg2) {
    s32 *var_s0;
    s32 *p;
    s32 *temp_v0;
    s32 *temp_v1;
    s32 *temp_v1_2;
    s32 temp_s2;
    s32 pool;

    if (arg0 == NULL) {
        return NULL;
    }
    var_s0 = (s32 *)arg0[4];
    while (var_s0 != NULL && func_0011A8A0(arg1, (const u8 *)var_s0[9]) != 0) {
        var_s0 = (s32 *)var_s0[0];
    }
    if (var_s0 == NULL) {
        var_s0 = func_01EE3570(arg1, arg0[8]);
        if (var_s0 == NULL) {
            return var_s0;
        }
        var_s0[6] = (s32)arg0;
        if (arg0[4] == 0) {
            arg0[4] = (s32)var_s0;
        }
        temp_v0 = (s32 *)arg0[5];
        if (temp_v0 != NULL) {
            temp_v0[0] = (s32)var_s0;
            var_s0[1] = arg0[5];
        }
        arg0[5] = (s32)var_s0;
    }
    if (arg2 != NULL) {
        temp_s2 = func_0011AB04(arg2);
        pool = arg0[8];
        var_s0[7] = 2;
        p = func_01EE3DB0(pool, temp_s2 + 1);
        var_s0[10] = (s32)p;
        if (p == NULL) {
            return p;
        }
        func_0011A370((u8 *)p, arg2, temp_s2);
        *((u8 *)var_s0[10] + temp_s2) = 0;
        var_s0[11] = temp_s2;
    } else {
        temp_v1 = (s32 *)var_s0[0];
        if (temp_v1 != NULL) {
            temp_v1[1] = var_s0[1];
        }
        temp_v1_2 = (s32 *)var_s0[1];
        if (temp_v1_2 != NULL) {
            temp_v1_2[0] = var_s0[0];
        }
        if (arg0[4] == (s32)var_s0) {
            arg0[4] = var_s0[0];
        }
        if (arg0[5] == (s32)var_s0) {
            arg0[5] = var_s0[1];
        }
    }
    return var_s0;
}
