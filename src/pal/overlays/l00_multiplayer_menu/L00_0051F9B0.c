#include "common.h"

extern s32 func_L00_0051FA48(void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_0051FE68(void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_0051FFB8(void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_005201B8(void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_005202C0(void *, s32, s32, s32, s32, s32, s32, s32);

// Dispatches on the state in arg1 to one of five handlers, passing all eight arguments
// on unchanged; any other state returns 2.
s32 func_L00_0051F9B0(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    switch (arg1) {
    case 1:
    case 10:
        return func_L00_0051FA48(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    case 4:
        return func_L00_005202C0(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    case 2:
        return func_L00_0051FE68(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    case 3:
        return func_L00_0051FFB8(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    case 9:
        return func_L00_005201B8(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    return 2;
}
