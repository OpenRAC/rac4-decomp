/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern u8 str_rtcomm_sock_cpp[];
extern void assert_fail(u8 *, s32);

/* Passes the 8-byte value at arg1+8 to `rt_address_format`, asserting that it succeeds, and returns 1. */
s32 rtcomm_sock_format_address(s32 arg0, u8 *arg1, s32 arg2) {
    u8 scratch[0x28] __attribute__((aligned(16)));
    struct __attribute__((packed)) PackedS64 { s64 value; };
    extern s32 rt_address_format(s32, struct PackedS64);
    s32 value3;

    *(s64 *)(scratch) = *(s64 *)(arg1 + 0x8);
    *(struct PackedS64 *)(scratch + 0x20) = *(struct PackedS64 *)(scratch);
    value3 = rt_address_format(arg2, *(struct PackedS64 *)(scratch + 0x20));
    if (value3 != 0) {
        assert_fail(str_rtcomm_sock_cpp, 0x137);
    }
    return 1;
}
