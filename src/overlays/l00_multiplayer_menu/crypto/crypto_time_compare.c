/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);

/* Compares two time values, stores -1, 0 or 1 in the result and returns 0; a null time counts as
   zero. */
s32 crypto_time_compare(u8 *time_a, u8 *time_b, s32 *result_out) {
    s32 zero[3];
    s32 *a;
    s32 *b;
    s32 result;

    libc_memset(zero, 0, 0xC);
    a = time_a ? (s32 *)(time_a + 8) : zero;
    b = time_b ? (s32 *)(time_b + 8) : zero;
    if (a[0] > b[0]) {
        result = 1;
    } else if (a[0] < b[0]) {
        result = -1;
    } else if ((u32)a[1] > (u32)b[1]) {
        result = 1;
    } else if ((u32)a[1] < (u32)b[1]) {
        result = -1;
    } else if ((u32)a[2] > (u32)b[2]) {
        result = 1;
    } else {
        result = (u32)a[2] < (u32)b[2] ? -1 : 0;
    }
    *result_out = result;
    return 0;
}
