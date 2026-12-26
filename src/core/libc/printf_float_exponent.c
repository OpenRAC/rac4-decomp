/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef s32 (*Write)(void *, s32 *, s32);
/* Mantissa format "0.%d", reached from both normalization paths. */
extern const char printf_exponent_fraction_format[];
extern s32 kprintf_ftoi(s64);
extern s32 format_to_output(Write, void *, s32 *, const char *, ...);

/* Prints a floating-point value in exponent form, 0.dddddde+n, through the output callback,
   limited by *remaining. Returns the number of characters counted. */
s32 printf_float_exponent(Write write, void *ctx, s32 *remaining, f64 value)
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
    digits = kprintf_ftoi((u64)(value * 1000000.0));
    length += format_to_output(write, ctx, remaining, printf_exponent_fraction_format, digits);
    if (exp >= 0)
        length += format_to_output(write, ctx, remaining, "e+%d", exp);
    else
        length += format_to_output(write, ctx, remaining, "e%d", exp);
    return length;
}
