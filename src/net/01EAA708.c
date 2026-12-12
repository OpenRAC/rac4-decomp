/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s8 D_00168B84[];
extern s32 D_00168B8C[];
extern s32 D_00168B90[];
extern u32 D_1B23BC[];
extern u32 D_1B23C0[];

/* Takes the next free slot of row arg1, stores arg2 there and returns the slot index through arg0. */
s32 func_01EAA708(u32 *arg0, u32 arg1, s32 arg2) {
    u32 *counts;
    s32 *p;
    u32 n;

    n = 0;
    if ((u8)D_00168B84[0] != 1) {
        return 5;
    }
    if (D_00168B8C[0] == 0) {
        return 5;
    }
    counts = (u32 *)D_00168B90[0];
    if (counts == 0) {
        return 5;
    }
    if (arg0 == 0) {
        return 2;
    }
    if (arg1 >= D_1B23C0[0]) {
        return 2;
    }
    if (counts[arg1] > D_1B23BC[0]) {
        return 0x3EB;
    }
    n = counts[arg1];
    counts[arg1] = n + 1;
    p = (s32 *)(((arg1 * D_1B23BC[0] + n) << 2) + D_00168B8C[0]);
    *arg0 = n;
    *p = arg2;
    return 0;
}
