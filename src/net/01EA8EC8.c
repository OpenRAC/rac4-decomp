/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_0016819C;
s32 func_0011A370(s32, s32, s32);
s32 func_0011A518(s32, s32, s32);

/* Copies 0x80 bytes from arg1 into the slot of D_0016819C chosen by arg0, or clears it when arg1 is 0. */
void func_01EA8EC8(s32 arg0, s32 arg1) {
    if (arg0 == -1) {
        if (arg1 != 0) {
            func_0011A370(D_0016819C + 0x104, arg1, 0x80);
        } else {
            func_0011A518(D_0016819C + 0x104, 0, 0x80);
        }
    } else if (arg0 == 0x80000000) {
        if (arg1 != 0) {
            func_0011A370(D_0016819C + 4, arg1, 0x80);
        } else {
            func_0011A518(D_0016819C + 4, 0, 0x80);
        }
    } else {
        if (arg1 != 0) {
            func_0011A370(D_0016819C + 0x84, arg1, 0x80);
        } else {
            func_0011A518(D_0016819C + 0x84, 0, 0x80);
        }
    }
}
