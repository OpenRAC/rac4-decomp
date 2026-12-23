/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_0040B788(void *arg0, void *arg1);

s32 func_0040B410(s32 error);

s32 func_0040B4D8(void *arg0, void *arg1)
{
    return func_0040B410(func_0040B788(arg0, arg1));
}
