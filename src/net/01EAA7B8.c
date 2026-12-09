/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern u8 D_00168B84;
extern s32 *D_00168B8C;
extern u32 *D_00168B90;
extern u32 D_1B23BC;
extern u32 D_1B23C0;

/* Inserts a value into the 2D table at (arg1, arg0) and updates the row's high-water count. */
s32 func_01EAA7B8(u32 arg0, u32 arg1, s32 arg2) {
    if (D_00168B84 != 1) {
        return 5;
    }
    if (D_00168B8C == 0) {
        return 5;
    }
    if (D_00168B90 == 0) {
        return 5;
    }
    if (arg0 >= 0x100) {
        return 2;
    }
    if (arg1 >= D_1B23C0) {
        return 2;
    }
    if (D_00168B90[arg1] > D_1B23BC) {
        return 0x3EB;
    }
    if (arg0 >= D_00168B90[arg1]) {
        D_00168B90[arg1] = arg0;
        D_00168B90[arg1]++;
    }
    if (D_00168B8C[arg1 * D_1B23BC + arg0] != 0) {
        return 0x3EA;
    }
    D_00168B8C[arg1 * D_1B23BC + arg0] = arg2;
    return 0;
}
