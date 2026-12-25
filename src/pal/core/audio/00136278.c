/* cflags: @ee29 -O2 -G2 */
#include "common.h"
#include "names/pal/core.h"

typedef struct {
    s32 type;
    const char *name;
    double arg1;
    double arg2;
    double result;
    s32 error;
} MathException;

extern f32 ieee754_asinf(f32);
extern s32 func_00135A90(f32);
extern f32 func_00135960(f32);
extern s32 func_00135390(MathException *);
extern double func_00131918(f32);
extern f32 func_00131628(double);
extern s32 func_0011A1A0(void);
extern const s32 D_00193F58;
extern const char D_00193FE0[];

/* Report an out-of-domain argument to the single-precision arcsine. */
f32 func_00136278__pal(f32 x)
{
    f32 result;
    MathException exc;

    result = ieee754_asinf(x);
    if (D_00193F58 == -1 || func_00135A90(x))
        return result;
    if (func_00135960(x) > 1.0f) {
        exc.type = 1;
        exc.name = D_00193FE0;
        exc.error = 0;
        exc.arg1 = exc.arg2 = func_00131918(x);
        exc.result = 0.0;
        if (D_00193F58 == 2 || !func_00135390(&exc))
            *(s32 *)func_0011A1A0() = 33;
        if (exc.error != 0)
            *(s32 *)func_0011A1A0() = exc.error;
        return func_00131628(exc.result);
    }
    return result;
}
