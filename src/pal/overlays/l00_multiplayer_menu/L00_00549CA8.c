/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050D938. */
#include "common.h"

extern s32 func_0040B410__pal(s32 code);
extern s32 func_0040BAB8__pal(void *a0, void *a1);

s32 func_L00_00549CA8(void *a0, void *a1)
{
    return func_0040B410__pal(func_0040BAB8__pal(a0, a1));
}
