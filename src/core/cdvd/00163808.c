/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_001634A8(s32);
u32 func_00163840();

/* Starts a disc read and waits for it to finish. Returns what the start returned. */
u32 func_00163808(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6) {
    u32 result;

    result = func_00163840();
    func_001634A8(1);
    return result;
}
