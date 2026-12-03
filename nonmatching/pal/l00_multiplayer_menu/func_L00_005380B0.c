/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL SCES_532.85 near miss. BYTES 10/312 (4 words differ).
 * The first subtraction result test and the sign-store and return delay slots differ.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_005380B0
 * nonmatching/pal/l00_multiplayer_menu/func_L00_005380B0.c --diff.
 */
#include "pal/l00_big_integer.h"

extern s32 func_L00_00537D88(PalBigInteger *, const PalBigInteger *, const PalBigInteger *);
extern s32 func_L00_00537EF8(PalBigInteger *, const PalBigInteger *, const PalBigInteger *);
extern PalBigInteger *func_L00_005387C8(PalBigInteger *, s32);
extern s32 func_L00_00538C70(const PalBigInteger *, const PalBigInteger *);

/* Subtract two signed limb integers. The destination must already exist. */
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
            s32 result;
            if (func_L00_00537EF8(destination, right, left) != 0) {
                result = 1;
                destination->negative = result;
            } else {
                result = 0;
            }
            return result;
        } else {
            if (func_L00_00537EF8(destination, left, right) == 0) {
                return 0;
            }
            destination->negative = 0;
        }
    }
    return 1;
}
