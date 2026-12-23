/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_0040BAB8(void *input, void *output);

s32 func_0040B410(s32 error);

s32 func_0040B518(void *input, void *output)
{
    return func_0040B410(func_0040BAB8(input, output));
}
