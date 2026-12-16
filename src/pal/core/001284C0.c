/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"

typedef s32 (*Write)(void *, s32 *, s32);
/* Mantissa format "0.%d", reached from both normalization paths. */
extern const char D_00192EA0__pal[];
extern s32 func_00128430(s64);
extern s32 func_00129458(Write, void *, s32 *, const char *, ...);

s32 func_001284C0(Write write, void *ctx, s32 *remaining, f64 value)
{
    s32 length = 0;
    s32 exp = 0;
    s32 digits;
    if (*remaining == 0)
        return 0;
    if (value < 0.0) {
        value = 0.0 - value;
        length = 1;
        write(ctx, remaining, '-');
        (*remaining)--;
    }
    if (value < 0.1) {
        while (value < 0.1) {
            value *= 10.0;
            exp--;
        }
    } else if (value >= 1.0) {
        while (value >= 1.0) {
            value /= 10.0;
            exp++;
        }
    }
    digits = func_00128430((u64)(value * 1000000.0));
    length += func_00129458(write, ctx, remaining, D_00192EA0__pal, digits);
    if (exp >= 0)
        length += func_00129458(write, ctx, remaining, "e+%d", exp);
    else
        length += func_00129458(write, ctx, remaining, "e%d", exp);
    return length;
}
