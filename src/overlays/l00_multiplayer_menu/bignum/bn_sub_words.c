/* RAC3 reference: OpenRAC/rac3-decomp PAL's func_L39_004FE100. */
#include "common.h"
#include "names/levels.h"

/* Subtracts word array right from left into result and returns the final borrow. */
u64 bn_sub_words(u64 *result, const u64 *a, const u64 *b, s32 count)
{
    u64 borrow = 0;
    u64 x;
    u64 y;

    if (count <= 0) {
        return 0;
    }
    for (;;) {
        x = a[0];
        y = b[0];
        result[0] = x - y - borrow;
        if (x != y) {
            borrow = x < y;
        }
        if (--count <= 0) {
            break;
        }

        x = a[1];
        y = b[1];
        result[1] = x - y - borrow;
        if (x != y) {
            borrow = x < y;
        }
        if (--count <= 0) {
            break;
        }

        x = a[2];
        y = b[2];
        result[2] = x - y - borrow;
        if (x != y) {
            borrow = x < y;
        }
        if (--count <= 0) {
            break;
        }

        x = a[3];
        y = b[3];
        result[3] = x - y - borrow;
        if (x != y) {
            borrow = x < y;
        }
        if (--count <= 0) {
            break;
        }
        a += 4;
        b += 4;
        result += 4;
    }
    return borrow;
}
