/*
 * BYTES 6/140. Bind the call to the resident function's Level 00 copy. The
 * compiler puts the decrement in the branch-likely delay slot rather than
 * at the join.
 * Check: python3 tools/check_func.py --version us func_L00_00596268 nonmatching/shared/func_L00_00596268.c --diff
 */
#include "common.h"
extern void func_00490878(void);
extern void func_L00_00607228(u8 *);
extern void func_L00_00676090(void);
extern void func_L00_0059A0B0(void);
extern s32 D_0021E730;
extern u8 *D_00343E78[];

void func_L00_00596268(void) {
    s32 count;
    u8 **cursor;
    u8 *object;
    if (D_0021E730 != 0) {
        func_00490878();
    } else {
        count = 9;
        object = D_00343E78[0];
        cursor = D_00343E78;
        do {
            cursor++;
            if (object != 0) {
                object = *(u8 **)(object + 0x2F00);
                if (object != 0) func_L00_00607228(object);
            }
            count--;
            object = *cursor;
        } while (count >= 0);
    }
    func_L00_00676090();
    func_L00_0059A0B0();
}
