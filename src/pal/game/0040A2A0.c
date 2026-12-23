/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0xC];
    s32 (*fC)(void *, s32, s32, s32, s32);
} Operations;

typedef struct {
    char _p0[0x10];
    Operations *f10;
    char _p14[0xC];
    void *f20;
} Object;

extern s32 func_00408260__pal(s32);

s32 func_0040A2A0__pal(Object *object, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    s32 result = object->f10->fC(object->f20, arg1, arg2, arg3, arg5);
    if (result != 0) {
        return func_00408260__pal(result);
    }
    return result;
}
