/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL near miss. SIZE ours 228 / disc 220.
 * The four-limb addition uses different loop scheduling and branch delay slots.
 * Reproduce using the explicit PAL text windows in L00_0053A330_0053A410.md.
 */
#include "common.h"

static inline u64 addLimb(u64 *destination, u64 left, u64 right, u64 carry)
{
    u64 withCarry = left + carry;
    u64 sum = withCarry + right;
    *destination = sum;
    return (withCarry < carry) + (sum < withCarry);
}

u64 func_L00_0053A330(u64 *out, const u64 *left, const u64 *right, s32 count)
{
    u64 carry;
    if (count <= 0) {
        return 0;
    }
    --count;
    carry = addLimb(&out[0], left[0], right[0], 0);
    while (count > 0) {
        --count;
        carry = addLimb(&out[1], left[1], right[1], carry);
        if (count <= 0) {
            break;
        }
        --count;
        carry = addLimb(&out[2], left[2], right[2], carry);
        if (count <= 0) {
            break;
        }
        --count;
        carry = addLimb(&out[3], left[3], right[3], carry);
        if (count <= 0) {
            break;
        }
        left += 4;
        right += 4;
        out += 4;
        --count;
        carry = addLimb(&out[0], left[0], right[0], carry);
    }
    return carry;
}
