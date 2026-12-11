/* cflags: -fno-schedule-insns2 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

/* Store the two 16-byte values into the record at +0x20 and +0x30 and return 1. */
s32 func_L01_00627B60(u128 arg0, s32 arg1, u128 *arg2, s32 arg3, u8 *arg4) {
    *(u128 *)(arg4 + 0x20) = arg0;
    *(u128 *)(arg4 + 0x30) = *arg2;
    return 1;
}
