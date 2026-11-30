/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

extern s32 func_003FD5F8(void *object);
extern s32 func_L00_00531310(s32 argument);
extern s32 func_L00_00543D90(void *object, s32 a, s32 b, s32 c, void *argument, s32 d);

s32 func_L00_00533118(void *object, s32 a, s32 b, s32 c, void *argument, s32 d)
{
    s32 result = func_003FD5F8(object);

    if (result != 0) {
        return result;
    }
    result = func_L00_00531310((s32)argument);
    if (result != 0) {
        return result;
    }
    return func_L00_00543D90(object, a, b, c, argument, d);
}
