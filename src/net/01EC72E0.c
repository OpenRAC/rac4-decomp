/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

extern s32 func_01EA9550(s32 *arg0, s64 arg1);
extern s32 func_01EA95C0(s32 *);
extern s32 D_0016954C[];
extern u32 D_00169550[];

/* Stores arg0 in D_00169550 once func_01EA9550 accepts it, after clearing the slot at D_0016954C through func_01EA95C0. */
s32 func_01EC72E0(u32 arg0) {
    s32 r;

    if (arg0 == 0) {
        return 2;
    }
    if (D_00169550[0] < arg0) {
        if (D_0016954C[0] != 0) {
            func_01EA95C0(D_0016954C);
        }
        r = func_01EA9550(D_0016954C, arg0);
        if (r != 0) {
            return r;
        }
        D_00169550[0] = arg0;
    }
    return 0;
}
