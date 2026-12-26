/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern s32 libc_printf(const char *, ...);

/* Passes its second argument to the debug printf as the format; the first argument is ignored. */
s32 system_context_debug_print(s32 unused, s32 format) {
    return libc_printf((const char *)format);
}
