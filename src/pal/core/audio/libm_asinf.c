/* cflags: @ee29 -O2 -G2 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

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
extern s32 libc_errno_ptr(void);
extern const s32 libm_error_convention;
extern const char str_asinf[];

/* Report an out-of-domain argument to the single-precision arcsine. */
f32 libm_asinf(f32 x)
{
    f32 result;
    MathException exc;

    result = ieee754_asinf(x);
    if (libm_error_convention == -1 || func_00135A90(x))
        return result;
    if (func_00135960(x) > 1.0f) {
        exc.type = 1;
        exc.name = str_asinf;
        exc.error = 0;
        exc.arg1 = exc.arg2 = func_00131918(x);
        exc.result = 0.0;
        if (libm_error_convention == 2 || !func_00135390(&exc))
            *(s32 *)libc_errno_ptr() = 33;
        if (exc.error != 0)
            *(s32 *)libc_errno_ptr() = exc.error;
        return func_00131628(exc.result);
    }
    return result;
}
