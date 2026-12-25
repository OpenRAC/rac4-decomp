/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_00403610(s32, s32, s32, s32, s32, s32, s32, s32);

/* Calls func_00403610 with the same arguments unless the length (the third) is 0; probably moves
   overlapping memory. */
void func_00403358(s32 destination, s32 arg1, s32 length, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    if (length) {
        func_00403610(destination, arg1, length, arg3, arg4, arg5, arg6, arg7);
    }
}
