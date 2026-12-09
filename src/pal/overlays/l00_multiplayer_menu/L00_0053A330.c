/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004FE020. */
#include "common.h"

u64 func_L00_0053A330(u64 *result, const u64 *left, const u64 *right, s32 remaining)
{
    u64 carry;
    u64 x;
    u64 y;

    if (remaining <= 0) {
        return 0;
    }
    carry = 0;
    for (;;) {
        x = left[0];
        x = x + carry;
        carry = x < carry;
        y = x + right[0];
        carry += y < x;
        result[0] = y;
        if (--remaining <= 0) {
            break;
        }

        x = left[1];
        x = x + carry;
        carry = x < carry;
        y = x + right[1];
        carry += y < x;
        result[1] = y;
        if (--remaining <= 0) {
            break;
        }

        x = left[2];
        x = x + carry;
        carry = x < carry;
        y = x + right[2];
        carry += y < x;
        result[2] = y;
        if (--remaining <= 0) {
            break;
        }

        x = left[3];
        x = x + carry;
        carry = x < carry;
        y = x + right[3];
        carry += y < x;
        result[3] = y;
        if (--remaining <= 0) {
            break;
        }
        left += 4;
        right += 4;
        result += 4;
    }
    return carry;
}
