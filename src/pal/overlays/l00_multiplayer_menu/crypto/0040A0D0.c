/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_00403230__pal(s32, s32, s32, s32, s32, s32, s32, s32);

/* Releases the buffer record at offset 0x20 of the object, passing the other arguments through. */
s32 func_0040A0D0__pal(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return func_00403230__pal(arg0 + 0x20, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
