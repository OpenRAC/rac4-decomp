/* cflags: -fno-schedule-insns */
#include "common.h"
s32 func_L00_007647B0(s32);                 /* extern */

/* On left, right or cross, plays menu sound 5, flips the row's on/off byte and returns 1. */
s32 func_L00_00711178(void *row, s32 event) {
    s32 var_v1;

    var_v1 = 0;
    if (((u32) (event - 3) < 2U) || (event == 7)) {
        func_L00_007647B0(5);
        var_v1 = 1;
        (*(u8 *)((u8 *)(row) + 0x5C)) = (u8) ((*(u8 *)((u8 *)(row) + 0x5C)) ^ 1);
    }
    return var_v1;
}
