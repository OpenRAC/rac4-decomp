/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_0040B9F8(s32, u16 *);
extern s32 func_0040B410__pal(s32);

s32 func_L00_00549C48(s32 arg0, u16 *arg1)
{
    return func_0040B410__pal(func_0040B9F8(arg0, arg1));
}
