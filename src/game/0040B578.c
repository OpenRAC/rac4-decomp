/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_0040BB20(void *arg0, void *arg1, s32 arg2);

s32 func_0040B410(s32 error);

s32 func_0040B578(void *arg0, void *arg1, s32 arg2)
{
    return func_0040B410(func_0040BB20(arg0, arg1, arg2));
}
