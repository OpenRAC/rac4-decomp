/* RAC3 reference: OpenRAC/rac3-decomp PAL's func_L39_004FE100. */
#include "common.h"

u64 func_L00_00539F10(u64 *result, const u64 *left, const u64 *right, s32 remaining)
{
    u64 borrow = 0;
    u64 x;
    u64 y;

    if (remaining <= 0) {
        return 0;
    }
    for (;;) {
        x = left[0];
        y = right[0];
        result[0] = x - y - borrow;
        if (x != y) {
            borrow = x < y;
        }
        if (--remaining <= 0) {
            break;
        }

        x = left[1];
        y = right[1];
        result[1] = x - y - borrow;
        if (x != y) {
            borrow = x < y;
        }
        if (--remaining <= 0) {
            break;
        }

        x = left[2];
        y = right[2];
        result[2] = x - y - borrow;
        if (x != y) {
            borrow = x < y;
        }
        if (--remaining <= 0) {
            break;
        }

        x = left[3];
        y = right[3];
        result[3] = x - y - borrow;
        if (x != y) {
            borrow = x < y;
        }
        if (--remaining <= 0) {
            break;
        }
        left += 4;
        right += 4;
        result += 4;
    }
    return borrow;
}
