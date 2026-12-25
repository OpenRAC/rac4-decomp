/* cflags: @ee296 -O2 -G0 */
#include "net_request.h"
#include "names/core.h"

extern char D_00199AF8[];
extern s32 libc_sprintf(char *, const char *, ...);
/* Writes a string and a number into the output buffer using a fixed format string, and returns
   0. */
s32 func_01EDEB28(char *text, s32 value, s32 unused, char *buffer)
{
    libc_sprintf(buffer, D_00199AF8, text, value);
    return 0;
}
