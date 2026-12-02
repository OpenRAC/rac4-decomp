/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 184 / disc 188. The independent four-limb subtraction starts after a nop at 0x0053A40C. One instruction word is missing in the surrounding flow.
 * Compare with tools/check_func.py --version pal func_L00_0053A410; use the retail span (188 bytes) if the catalogue joins entries.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_0053A410
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0053A410.c --diff. */
#include "common.h"

static inline u64 subtractLimb(u64 *destination, u64 left, u64 right, u64 borrow)
{
    *destination = left - right - borrow;
    if (left != right) {
        return left < right;
    }
    return borrow;
}

u64 func_L00_0053A410(u64 *out, const u64 *left, const u64 *right, s32 count)
{
    u64 borrow = 0;
    while (count > 0) {
        borrow = subtractLimb(&out[0], left[0], right[0], borrow);
        if (--count <= 0) {
            break;
        }
        borrow = subtractLimb(&out[1], left[1], right[1], borrow);
        if (--count <= 0) {
            break;
        }
        borrow = subtractLimb(&out[2], left[2], right[2], borrow);
        if (--count <= 0) {
            break;
        }
        borrow = subtractLimb(&out[3], left[3], right[3], borrow);
        --count;
        left += 4;
        right += 4;
        out += 4;
    }
    return borrow;
}
