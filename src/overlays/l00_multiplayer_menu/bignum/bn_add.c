/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern int BN_uadd(void *r, void *a, void *b);
extern int bn_usub(void *r, void *a, void *b);
extern s32 bn_ucmp();

// Signed add: same +0xC flags add the magnitudes, different flags subtract the smaller from the larger.
s32 BN_add(u8 *result, u8 *lhs, u8 *rhs) {
    u8 *swap;

    if (*(s32 *)(lhs + 0xC) ^ *(s32 *)(rhs + 0xC)) {
        if (*(s32 *)(lhs + 0xC)) {
            swap = lhs;
            lhs = rhs;
            rhs = swap;
        }
        if (bn_ucmp(lhs, rhs) < 0) {
            if (!bn_usub(result, rhs, lhs)) {
                return 0;
            }
            *(s32 *)(result + 0xC) = 1;
        } else {
            if (!bn_usub(result, lhs, rhs)) {
                return 0;
            }
            *(s32 *)(result + 0xC) = 0;
        }
        return 1;
    }
    if (*(s32 *)(lhs + 0xC)) {
        *(s32 *)(result + 0xC) = 1;
    } else {
        *(s32 *)(result + 0xC) = 0;
    }
    if (!BN_uadd(result, lhs, rhs)) {
        return 0;
    }
    return 1;
}
