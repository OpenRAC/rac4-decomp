/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing -fno-strength-reduce */
/* SIZE ours 196 / disc 200.
 * Signed comparison. The null-input return and the delay slots at loop
 * entry and exit differ. The indexed do-while reproduces the loop body.
 * python tools/check_func.py --version pal func_L00_00538CE0 nonmatching/pal/l00_multiplayer_menu/func_L00_00538CE0.c
 */
#include "common.h"

typedef struct {
    u64 *words;
    s32 count;
    s32 capacity;
    s32 negative;
    s32 flags;
} PalBigInteger;

/* Compare signed integers by sign, count, then most significant limb. */
s32 func_L00_00538CE0(const PalBigInteger *left, const PalBigInteger *right) {
    s32 greater;
    s32 less;
    s32 i;
    const u64 *leftWords;
    const u64 *rightWords;

    if (left == 0 || right == 0) {
        return left != 0 ? -1 : right != 0;
    }

    if (left->negative != right->negative) {
        return left->negative == 0 ? 1 : -1;
    }
    if (left->negative == 0) {
        greater = 1;
        less = -1;
    } else {
        greater = -1;
        less = 1;
    }

    if (left->count > right->count) {
        return greater;
    }
    if (left->count < right->count) {
        return less;
    }

    i = left->count - 1;
    if (i >= 0) {
        leftWords = left->words;
        rightWords = right->words;
        do {
            if (leftWords[i] > rightWords[i]) {
                return greater;
            }
            if (leftWords[i] < rightWords[i]) {
                return less;
            }
        } while (--i >= 0);
    }
    return 0;
}
