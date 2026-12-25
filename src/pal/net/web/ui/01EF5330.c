/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

extern u8 D_0019C940[];
extern void assert_fail(u8 *, s32);

/* Passes the 8-byte value at arg1+8 to func_01EA8C38, asserting that it succeeds, and returns 1. */
s32 func_01EF5330__pal(s32 arg0, u8 *arg1, s32 arg2) {
    u8 scratch[0x28] __attribute__((aligned(16)));
    struct __attribute__((packed)) PackedS64 { s64 value; };
    extern s32 func_01EA8C38(s32, struct PackedS64);
    s32 value3;

    *(s64 *)(scratch) = *(s64 *)(arg1 + 0x8);
    *(struct PackedS64 *)(scratch + 0x20) = *(struct PackedS64 *)(scratch);
    value3 = func_01EA8C38(arg2, *(struct PackedS64 *)(scratch + 0x20));
    if (value3 != 0) {
        assert_fail(D_0019C940, 0x137);
    }
    return 1;
}
