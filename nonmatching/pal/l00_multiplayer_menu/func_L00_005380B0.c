/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 304 / disc 312.
 * Signed subtraction. The first subtraction result test reuses the earlier
 * failure block. Retail branches over a local zero-return path and jumps
 * to a separate success block after storing the sign.
 * python tools/check_func.py --version pal func_L00_005380B0 nonmatching/pal/l00_multiplayer_menu/func_L00_005380B0.c
 */
#include "common.h"

typedef struct {
    u64 *words;
    s32 count;
    s32 capacity;
    s32 negative;
    s32 flags;
} PalBigInteger;

extern s32 func_L00_00537D88(PalBigInteger *, const PalBigInteger *, const PalBigInteger *);
extern s32 func_L00_00537EF8(PalBigInteger *, const PalBigInteger *, const PalBigInteger *);
extern PalBigInteger *func_L00_005387C8(PalBigInteger *, s32);
extern s32 func_L00_00538C70(const PalBigInteger *, const PalBigInteger *);

/* Subtract two signed limb integers into an existing destination. */
s32 func_L00_005380B0(PalBigInteger *destination, const PalBigInteger *left,
                      const PalBigInteger *right) {
    s32 add = 0;
    s32 negative = 0;
    s32 capacity;

    if (left->negative) {
        if (right->negative) {
            const PalBigInteger *swap = left;
            left = right;
            right = swap;
        } else {
            add = 1;
            negative = 1;
        }
    } else {
        add = right->negative != 0;
    }

    if (add) {
        if (func_L00_00537D88(destination, left, right) == 0) {
            return 0;
        }
        destination->negative = negative;
    } else {
        capacity = left->count > right->count ? left->count : right->count;
        if (destination->capacity < capacity) {
            if (func_L00_005387C8(destination, capacity) == 0) {
                return 0;
            }
        } else if (destination == 0) {
            return 0;
        }

        if (func_L00_00538C70(left, right) < 0) {
            if (func_L00_00537EF8(destination, right, left) != 0) {
                destination->negative = 1;
            } else {
                return 0;
            }
        } else {
            if (func_L00_00537EF8(destination, left, right) == 0) {
                return 0;
            }
            destination->negative = 0;
        }
    }
    return 1;
}
