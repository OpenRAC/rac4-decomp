/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern s32 deci2_call(s32, void *);

/* Prints a string on the debug console through the DECI2 kernel request 0x10. */
s32 kputs(s32 str) {
    s32 tmp = str;
    return deci2_call(0x10, &tmp);
}
