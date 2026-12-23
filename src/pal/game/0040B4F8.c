/* cflags: @ee296 -O2 -G0 */
#include "common.h"

// Error codes of the crypto library (0x258, 0x800-0x809) turned into the
// library's own codes, and wrappers that convert the result of each call.

extern s32 func_0040B730(void *source, void *output);

s32 func_0040B410__pal(s32 error);

s32 func_0040B4F8__pal(void *source, void *output)
{
    return func_0040B410__pal(func_0040B730(source, output));
}
