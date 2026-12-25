/* cflags: -G0 */
#include "common.h"

extern s32 D_00169510[];

/* Stores the global word at 0x169510 through the pointer and returns 0. */
s32 func_01EC2268(s32 out) {
    (*(s32 *)((out + 0))) = D_00169510[0];
    return 0;
}
