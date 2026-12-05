/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u64 *f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type1;

extern int func_L00_00537888(Type1 *r, Type1 *a, Type1 *b);
extern int func_L00_005379F8(Type1 *r, Type1 *a, Type1 *b);
extern int func_L00_005382C8(int a1, int a2);
extern s32 func_L00_00538770();

/* Subtracts two signed multiword integers, returning zero if the operation fails. */
s32 func_L00_00537BB0(Type1 *r, Type1 *a, Type1 *b)
{
    s32 add = 0;
    s32 neg = 0;
    s32 n;

    if (a->fC != 0) {
        if (b->fC != 0) {
            Type1 *t = a;
            a = b;
            b = t;
        } else {
            add = 1;
            neg = 1;
        }
    } else {
        add = b->fC != 0;
    }

    if (add) {
        if (!func_L00_00537888(r, a, b)) {
            return 0;
        }
        r->fC = neg;
    } else {
        n = a->f4 > b->f4 ? a->f4 : b->f4;
        if ((r->f8 < n ? func_L00_005382C8((int)r, n) : (int)r) == 0) {
            return 0;
        }
        if (func_L00_00538770(a, b) < 0) {
            if (!func_L00_005379F8(r, b, a)) {
                return 0;
            }
            r->fC = 1;
        } else {
            if (!func_L00_005379F8(r, a, b)) {
                return 0;
            }
            r->fC = 0;
        }
    }
    return 1;
}
