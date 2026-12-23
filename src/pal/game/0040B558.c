/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_0040B748(s32 arg0, s32 arg1, s32 arg2, void *arg3);

s32 func_0040B410__pal(s32 error);

s32 func_0040B558__pal(s32 arg0, s32 arg1, s32 arg2, void *arg3)
{
    return func_0040B410__pal(func_0040B748(arg0, arg1, arg2, arg3));
}
