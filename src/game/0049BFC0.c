#include "common.h"

/* Move one 52-byte record of the table towards a new point, or reset it when its timer is not positive. */
extern void func_00497880(s32, void *, void *);
extern u8 D_306F28[];
extern u8 D_306F2C[];
extern u8 D_3070D8[];

void func_0049BFC0(s32 arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3)
{
    f32 tmp[2];
    f32 *rec;
    f32 t0;
    f32 t1;
    f32 t2;
    f32 t3;

    if (arg0 == 4) {
        rec = (f32 *)((arg1 * 0x34) + D_306F2C);
    } else {
        rec = (f32 *)((D_3070D8 + (arg0 << 9)) + arg1 * 0x34);
    }
    if (arg2 != D_306F28[0]) {
        func_00497880(arg0, tmp, &tmp[1]);
        if (arg2 != 0) {
            fparg0 -= tmp[0];
            fparg1 -= tmp[1];
        } else if (D_306F28[0] != 0) {
            fparg0 += tmp[0];
            fparg1 += tmp[1];
        }
    }
    if (rec[10] > 0.0f) {
        t1 = rec[5] + rec[1];
        t3 = rec[6] + rec[2];
        t2 = rec[7] + rec[3];
        t0 = rec[8] + rec[4];
        rec[5] = t1;
        rec[0] = 0.0f;
        rec[6] = t3;
        rec[1] = fparg0 - t1;
        rec[7] = t2;
        rec[2] = fparg1 - t3;
        rec[3] = fparg2 - t2;
        rec[8] = t0;
        rec[4] = fparg3 - t0;
    } else {
        rec[0] = 1.0f;
        rec[6] = fparg1;
        rec[7] = fparg2;
        rec[8] = fparg3;
        rec[1] = 0.0f;
        rec[2] = 0.0f;
        rec[3] = 0.0f;
        rec[4] = 0.0f;
        rec[5] = fparg0;
    }
}
