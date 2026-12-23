/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_00512488 and func_L39_00512510. */
#include "common.h"

typedef struct {
    s32 capacity;
    s32 length;
    u64 *limbs;
} LargeInteger;

extern s32 func_0040F570(u64, LargeInteger *);
extern s32 func_0040EA70(LargeInteger *, LargeInteger *);
extern s32 func_004106A0__pal(LargeInteger *, LargeInteger *, LargeInteger *, LargeInteger *);
extern void func_00410468(s32 *);
extern void func_00410478(LargeInteger *);
extern s32 func_00410ED0(LargeInteger *, LargeInteger *, LargeInteger *);
extern s32 func_00410FF0(LargeInteger *, LargeInteger *, LargeInteger *, LargeInteger *);
extern s32 func_00413B10__pal(s32);

s32 func_00410090__pal(LargeInteger *, LargeInteger *, LargeInteger *, s32);

s32 func_00410008__pal(LargeInteger *base, const LargeInteger *exponent, LargeInteger *modulus, LargeInteger *result, s32 bits, s32 context)
{
    if (bits < 2) {
        if (exponent->limbs[0] == 0) {
            return func_0040F570(1, result);
        }
        return func_0040EA70(base, result);
    }
    if (exponent->limbs[0] == 3) {
        return func_00410090__pal(base, modulus, result, context);
    }
    return func_004106A0__pal(base, base, modulus, result);
}

s32 func_00410090__pal(LargeInteger *base, LargeInteger *modulus, LargeInteger *result, s32 context)
{
    LargeInteger square;
    LargeInteger scratch;
    s32 status;

    func_00410468((s32 *)&square);
    func_00410468((s32 *)&scratch);
    do {
        status = func_00410ED0(base, base, &square);
        if (status != 0) {
            break;
        }
        status = func_00410FF0(&square, modulus, &scratch, result);
        if (status != 0) {
            break;
        }
        status = func_00413B10__pal(context);
        if (status != 0) {
            break;
        }
        status = func_00410ED0(base, result, &square);
        if (status != 0) {
            break;
        }
        status = func_00410FF0(&square, modulus, &scratch, result);
    } while (0);
    func_00410478(&square);
    func_00410478(&scratch);
    return status;
}
