/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004FE020. */
#include "common.h"
#include "names/pal/levels.h"

/* Adds two arrays of 64-bit words of length remaining into result and returns the final carry. */
u64 bn_add_words(u64 *result, const u64 *a, const u64 *b, s32 count)
{
    u64 carry;
    u64 term;
    u64 sum;

    if (count <= 0) {
        return 0;
    }
    carry = 0;
    for (;;) {
        term = a[0];
        term = term + carry;
        carry = term < carry;
        sum = term + b[0];
        carry += sum < term;
        result[0] = sum;
        if (--count <= 0) {
            break;
        }

        term = a[1];
        term = term + carry;
        carry = term < carry;
        sum = term + b[1];
        carry += sum < term;
        result[1] = sum;
        if (--count <= 0) {
            break;
        }

        term = a[2];
        term = term + carry;
        carry = term < carry;
        sum = term + b[2];
        carry += sum < term;
        result[2] = sum;
        if (--count <= 0) {
            break;
        }

        term = a[3];
        term = term + carry;
        carry = term < carry;
        sum = term + b[3];
        carry += sum < term;
        result[3] = sum;
        if (--count <= 0) {
            break;
        }
        a += 4;
        b += 4;
        result += 4;
    }
    return carry;
}
