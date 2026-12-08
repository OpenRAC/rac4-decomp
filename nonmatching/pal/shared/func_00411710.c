/* cflags: @ee296 -Os -G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 188/444 (66 words differ).
 *
 * Best candidate: dec08w/p8.c, BYTES 188/444 (66 words), @ee296 -Os -G0. A backward entry
 * branch matches the retail copy-block placement. Both scratch initializers receive real
 * three-word arrays through unions. The estimate uses the mapped 118D0 with the divisor high
 * word, numerator high words, and quotient and remainder outputs in retail order. It retains
 * the retail ignored multiply status. Two positive-sized limb vectors are required on the
 * estimate path, and the quotient must already have storage there.
 *
 * The target clamps into a0 with slti/movn, while p8 uses movz into an initially zero a0 and
 * schedules the subtract ahead of the preceding branch. Denominator and scratch/count
 * registers differ, the quotient value and length stores are reordered, and the capacity
 * checks carry different delay-slot operations. Eight attempts exhausted. Next work needs the
 * two clamp lifetimes plus a consistent limb-view declaration shared with 00412BB0. Check
 * main, frontbin, and level_00 copies when near enough.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_00411710 nonmatching/pal/shared/func_00411710.c --diff
 */
#include "common.h"

typedef struct { s32 cap, n; u64 *d; } S;
extern void func_00410468(s32 *);
extern void func_00410478(S *);
extern s32 func_0040EA70(S *, S *);
extern s32 func_00412BB0(s32, S *);
extern void func_004118D0(u64, u64, u64, u64 *, u64 *);
extern s32 func_00410ED0(S *, S *, S *);
extern s32 func_004105C0(s32, S *);

/* Estimate a quotient limb and compute its product, or clear both outputs. */
s32 func_00411710(S *numerator, S *denominator, S *quotient, S *product)
{
    union { S array; s32 words[3]; } a, b;
    u64 q, r;
    s32 an, bn, cut, status;

    func_00410468(a.words);
    func_00410468(b.words);
    bn = denominator->n;
    goto select;
estimate:
    {
        status = func_0040EA70(numerator, &a.array);
        if (status != 0) goto out;
        status = func_0040EA70(denominator, &b.array);
        if (status != 0) goto out;
        cut = an - 3;
        func_00412BB0(cut >= 0 ? cut : 0, &a.array);
        cut = bn - 2;
        func_00412BB0(cut >= 0 ? cut : 0, &b.array);
        func_004118D0(b.array.d[b.array.n - 1], a.array.d[a.array.n - 1], a.array.d[a.array.n - 2], &q, &r);
        quotient->d[0] = q;
        quotient->n = 1;
        func_00410ED0(quotient, denominator, product);
        goto out;
    }
select:
    an = numerator->n;
    if (bn < an) goto estimate;
    {
        if (product->cap <= 0) {
            status = func_004105C0(2, product);
            if (status != 0) goto out;
        }
        product->d[0] = 0;
        product->n = 1;
        if (quotient->cap <= 0) {
            status = func_004105C0(2, quotient);
            if (status != 0) goto out;
        }
        status = 0;
        quotient->d[0] = 0;
        quotient->n = 1;
    }
out:
    func_00410478(&a.array);
    func_00410478(&b.array);
    return status;
}
