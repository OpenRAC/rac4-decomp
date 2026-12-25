/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern s32 func_00126FD0(s32, void *);

/* Prints a string on the debug console through the DECI2 kernel request 0x10. */
s32 kputs(s32 str) {
    s32 tmp = str;
    return func_00126FD0(0x10, &tmp);
}
