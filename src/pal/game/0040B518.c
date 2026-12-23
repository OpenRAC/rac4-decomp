/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_0040BAB8(void *input, void *output);

s32 func_0040B410__pal(s32 error);

s32 func_0040B518__pal(void *input, void *output)
{
    return func_0040B410__pal(func_0040BAB8(input, output));
}
