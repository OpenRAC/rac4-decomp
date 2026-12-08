/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 100/276 (43 words differ).
 *
 * Best candidate: dec08w/p8.c, BYTES 100/276 (43 words), @ee296 -Os -G0 -mno-split-addresses.
 * A shared sign store with the scaling block before it recovers retail's two backward edges.
 * The first multiplication and unequal-sign addition retain their error returns. The
 * equal-sign 123E8 path deliberately returns the prior zero status when the callee fails, as
 * the retail epilogue does. The output factor is written by 123E8 on the path that consumes
 * it.
 *
 * The prologue exchanges saved argument registers, the multiply inputs and destination are
 * swapped, and one result guard remains ordinary instead of likely. The sign-store block is
 * shifted by one word around the first call. Eight attempts exhausted. A new reconstruction
 * needs to preserve the lifetimes of the sign calculation and the status through the shared
 * epilogue. Frontbin and level_00 copies remain to verify after a match.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_004122D0 nonmatching/pal/shared/func_004122D0.c --diff
 */
#include "common.h"

typedef struct { s32 cap, n; u64 *d; } S;
extern s32 func_0040EA70(S *, S *);
extern s32 func_00410ED0(S *, S *, S *);
extern s32 func_0040EB70(S *, S *, S *);
extern s32 func_004123E8(s32, s32, s32 *, s32);

/* Multiply the operands, then combine the result with the accumulated value. */
s32 func_004122D0(S *dst, S *result, S *lhs, s32 *sign, s32 *otherSign, S *accumulator, S *rhs)
{
    s32 oldSign = *sign;
    s32 factor;
    s32 status, nextSign;

    *sign = *otherSign;
    goto multiply;
scaled:
    nextSign = (s32)((u32)factor * (u32)nextSign);
combine:
    *otherSign = nextSign;
    status = func_0040EA70(rhs, accumulator);
    if (status != 0) goto out;
    status = func_0040EA70(dst, rhs);
    goto out;
multiply:
    status = func_00410ED0(lhs, rhs, result);
    if (status != 0) goto out;
    if (*otherSign != oldSign) {
        status = func_0040EB70(accumulator, result, dst);
        if (status != 0) goto out;
        nextSign = (s32)(0U - (u32)*otherSign);
        goto combine;
    }
    if (func_004123E8((s32)accumulator, (s32)result, &factor, (s32)dst) != status) goto out;
    nextSign = *otherSign;
    goto scaled;
out:
    return status;
}
