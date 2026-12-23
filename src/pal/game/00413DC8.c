/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Object Object;

typedef struct {
    s32 (*f0)(Object *, s32, s32);
} Operations;

struct Object {
    char _p0[0x30];
    s32 f30;
    s32 f34;
    s32 f38;
    char _p3C[4];
    Operations *f40;
};

extern s32 func_0040A1C8(Object *, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_0040A258(Object *, s32, s32 *, s32, s32, s32);

s32 func_00413DC8__pal(Object *object, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    s32 value;
    s32 result;

    result = object->f40->f0(object, arg4, arg5);
    if (result != 0) {
        return result;
    }
    result = func_0040A1C8(object, arg1, arg2, arg3, object->f30, object->f34, 0, arg5);
    if (result != 0) {
        return result;
    }
    result = func_0040A258(object, 0, &value, 0, 0, arg5);
    if (result == 0) {
        object->f38 = 0;
    }
    return result;
}
