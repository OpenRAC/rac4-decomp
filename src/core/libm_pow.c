/* cflags: @ee29 -O2 -G2 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 type;
    const char *name;
    double arg1;
    double arg2;
    double result;
    s32 error;
} MathException;

extern double ieee754_pow(double, double);
extern double libm_rint(double);
extern s32 func_00135338(double);
extern s32 func_00135358(double);
extern s32 func_00135390(MathException *);
extern s32 *libc_errno_ptr(void);
extern const double pow_error_infinity;
extern const s32 libm_error_convention;
extern const char str_pow[];

/* Raise x to the power y, and report arguments outside the domain, overflow and underflow through the
   error handler and errno, as the selected error convention asks. */
double libm_pow(double x, double y)
{
    double z;
    MathException exc;

    z = ieee754_pow(x, y);
    if (libm_error_convention == -1 || func_00135358(y))
        return z;
    if (func_00135358(x)) {
        if (y == 0.0) {
            exc.type = 1;
            exc.name = str_pow;
            exc.error = 0;
            exc.arg1 = x;
            exc.arg2 = y;
            exc.result = x;
            if (libm_error_convention == 2)
                exc.result = 1.0;
            else if (!func_00135390(&exc))
                *libc_errno_ptr() = 33;
            if (exc.error != 0)
                *libc_errno_ptr() = exc.error;
            return exc.result;
        }
        return z;
    }
    if (x == 0.0) {
        if (y == 0.0) {
            exc.type = 1;
            exc.name = str_pow;
            exc.error = 0;
            exc.arg1 = x;
            exc.arg2 = y;
            exc.result = 0.0;
            if (libm_error_convention != 0)
                exc.result = 1.0;
            else if (!func_00135390(&exc))
                *libc_errno_ptr() = 33;
            if (exc.error != 0)
                *libc_errno_ptr() = exc.error;
            return exc.result;
        }
        if (func_00135338(y) && y < 0.0) {
            exc.type = 1;
            exc.name = str_pow;
            exc.error = 0;
            exc.arg1 = x;
            exc.arg2 = y;
            if (libm_error_convention == 0)
                exc.result = 0.0;
            else
                exc.result = -pow_error_infinity;
            if (libm_error_convention == 2 || !func_00135390(&exc))
                *libc_errno_ptr() = 33;
            if (exc.error != 0)
                *libc_errno_ptr() = exc.error;
            return exc.result;
        }
        return z;
    }
    if (!func_00135338(z)) {
        if (func_00135338(x) && func_00135338(y)) {
            if (func_00135358(z)) {
                exc.type = 1;
                exc.name = str_pow;
                exc.error = 0;
                exc.arg1 = x;
                exc.arg2 = y;
                if (libm_error_convention == 0)
                    exc.result = 0.0;
                else
                    exc.result = 0.0 / 0.0;
                if (libm_error_convention == 2 || !func_00135390(&exc))
                    *libc_errno_ptr() = 33;
            } else {
                exc.type = 3;
                exc.name = str_pow;
                exc.error = 0;
                exc.arg1 = x;
                exc.arg2 = y;
                if (libm_error_convention == 0) {
                    exc.result = 3.40282346638528860e+38;
                    y *= 0.5;
                    if (x < 0.0 && libm_rint(y) != y)
                        exc.result = -3.40282346638528860e+38;
                } else {
                    exc.result = pow_error_infinity;
                    y *= 0.5;
                    if (x < 0.0 && libm_rint(y) != y)
                        exc.result = -pow_error_infinity;
                }
                if (libm_error_convention == 2 || !func_00135390(&exc))
                    *libc_errno_ptr() = 34;
            }
            if (exc.error != 0)
                *libc_errno_ptr() = exc.error;
            return exc.result;
        }
    }
    if (z == 0.0 && func_00135338(x) && func_00135338(y)) {
        exc.type = 4;
        exc.name = str_pow;
        exc.error = 0;
        exc.arg1 = x;
        exc.arg2 = y;
        exc.result = 0.0;
        if (libm_error_convention == 2 || !func_00135390(&exc))
            *libc_errno_ptr() = 34;
        if (exc.error != 0)
            *libc_errno_ptr() = exc.error;
        return exc.result;
    }
    return z;
}
