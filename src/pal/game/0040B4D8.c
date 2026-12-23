/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_0040B788__pal(void *arg0, void *arg1);

s32 func_0040B410__pal(s32 error);

s32 func_0040B4D8__pal(void *arg0, void *arg1)
{
    return func_0040B410__pal(func_0040B788__pal(arg0, arg1));
}
