/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"
#include "names/loader.h"

typedef s32 (*Write)(void *, s32 *, s32);
/* Mantissa format "0.%d", reached from both normalization paths. */
extern const char loader_kprintf_digits_format[];
extern s32 loader_kprintf_ftoi(s64);
extern s32 loader_kprintf_bounded(Write, void *, s32 *, const char *, ...);

/* Prints a double as 0.ddde+x; returns the number of characters. */
s32 loader_kprintf_print_double(Write write, void *ctx, s32 *remaining, f64 value)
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
    digits = loader_kprintf_ftoi((u64)(value * 1000000.0));
    length += loader_kprintf_bounded(write, ctx, remaining, loader_kprintf_digits_format, digits);
    if (exp >= 0)
        length += loader_kprintf_bounded(write, ctx, remaining, "e+%d", exp);
    else
        length += loader_kprintf_bounded(write, ctx, remaining, "e%d", exp);
    return length;
}
