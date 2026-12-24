/* cflags: @ee29 -O2 -G2 */
#include "common.h"

typedef struct {
    s32 type;
    const char *name;
    double arg1;
    double arg2;
    double result;
    s32 error;
} MathException;

extern double func_00131E80(double, double);
extern double func_001353B8(double);
extern s32 func_00135338(double);
extern s32 func_00135358(double);
extern s32 func_00135390(MathException *);
extern s32 *func_0011A1A0(void);
extern const double D_00193ED0;
extern const s32 D_00193ED8;
extern const char D_00193F30[];

/* Raise x to the power y, and report arguments outside the domain, overflow and underflow through the
   error handler and errno, as the selected error convention asks. */
double func_00135D38(double x, double y)
{
    double z;
    MathException exc;

    z = func_00131E80(x, y);
    if (D_00193ED8 == -1 || func_00135358(y))
        return z;
    if (func_00135358(x)) {
        if (y == 0.0) {
            exc.type = 1;
            exc.name = D_00193F30;
            exc.error = 0;
            exc.arg1 = x;
            exc.arg2 = y;
            exc.result = x;
            if (D_00193ED8 == 2)
                exc.result = 1.0;
            else if (!func_00135390(&exc))
                *func_0011A1A0() = 33;
            if (exc.error != 0)
                *func_0011A1A0() = exc.error;
            return exc.result;
        }
        return z;
    }
    if (x == 0.0) {
        if (y == 0.0) {
            exc.type = 1;
            exc.name = D_00193F30;
            exc.error = 0;
            exc.arg1 = x;
            exc.arg2 = y;
            exc.result = 0.0;
            if (D_00193ED8 != 0)
                exc.result = 1.0;
            else if (!func_00135390(&exc))
                *func_0011A1A0() = 33;
            if (exc.error != 0)
                *func_0011A1A0() = exc.error;
            return exc.result;
        }
        if (func_00135338(y) && y < 0.0) {
            exc.type = 1;
            exc.name = D_00193F30;
            exc.error = 0;
            exc.arg1 = x;
            exc.arg2 = y;
            if (D_00193ED8 == 0)
                exc.result = 0.0;
            else
                exc.result = -D_00193ED0;
            if (D_00193ED8 == 2 || !func_00135390(&exc))
                *func_0011A1A0() = 33;
            if (exc.error != 0)
                *func_0011A1A0() = exc.error;
            return exc.result;
        }
        return z;
    }
    if (!func_00135338(z)) {
        if (func_00135338(x) && func_00135338(y)) {
            if (func_00135358(z)) {
                exc.type = 1;
                exc.name = D_00193F30;
                exc.error = 0;
                exc.arg1 = x;
                exc.arg2 = y;
                if (D_00193ED8 == 0)
                    exc.result = 0.0;
                else
                    exc.result = 0.0 / 0.0;
                if (D_00193ED8 == 2 || !func_00135390(&exc))
                    *func_0011A1A0() = 33;
            } else {
                exc.type = 3;
                exc.name = D_00193F30;
                exc.error = 0;
                exc.arg1 = x;
                exc.arg2 = y;
                if (D_00193ED8 == 0) {
                    exc.result = 3.40282346638528860e+38;
                    y *= 0.5;
                    if (x < 0.0 && func_001353B8(y) != y)
                        exc.result = -3.40282346638528860e+38;
                } else {
                    exc.result = D_00193ED0;
                    y *= 0.5;
                    if (x < 0.0 && func_001353B8(y) != y)
                        exc.result = -D_00193ED0;
                }
                if (D_00193ED8 == 2 || !func_00135390(&exc))
                    *func_0011A1A0() = 34;
            }
            if (exc.error != 0)
                *func_0011A1A0() = exc.error;
            return exc.result;
        }
    }
    if (z == 0.0 && func_00135338(x) && func_00135338(y)) {
        exc.type = 4;
        exc.name = D_00193F30;
        exc.error = 0;
        exc.arg1 = x;
        exc.arg2 = y;
        exc.result = 0.0;
        if (D_00193ED8 == 2 || !func_00135390(&exc))
            *func_0011A1A0() = 34;
        if (exc.error != 0)
            *func_0011A1A0() = exc.error;
        return exc.result;
    }
    return z;
}
