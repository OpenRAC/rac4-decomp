/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_0040B808(s32, u16 *);
extern s32 func_0040B410(s32);

s32 func_L00_005497C8(s32 arg0, u16 *arg1)
{
    return func_0040B410(func_0040B808(arg0, arg1));
}
