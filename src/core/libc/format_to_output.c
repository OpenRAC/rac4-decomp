/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef s32 (*Write)(void *context, s32 *remaining, s32 character);

extern s32 kprintf_format(Write write, void *context, s32 count,
                         const char *format, void *arguments);

/* Variadic front end of kprintf_format: formats into the given output callback and subtracts the
   characters written from *remaining. Returns that count. */
s32 format_to_output(Write write, void *context, s32 *remaining, const char *format, ...)
{
    /* Four remaining eight-byte GPR slots precede the first stack argument. */
    void *arguments = (char *)__builtin_next_arg(format) - 4 * sizeof(u64);
    s32 result = kprintf_format(write, context, *remaining, format, arguments);

    *remaining = (s32)((u32)*remaining - (u32)result);
    return result;
}
