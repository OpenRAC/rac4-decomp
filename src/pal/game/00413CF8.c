/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
} Slot;

typedef struct {
    char _p0[4];
    Slot *f4;
    char _p8[0x38];
    s32 *f40;
} Object;

extern s32 func_0040A178(Object *);
extern s32 func_00414088__pal(Object *, s32);

s32 func_00413CF8__pal(Object *object)
{
    s32 result;

    object->f4->f4 = 0;
    result = func_0040A178(object);
    if (result != 0) {
        return result;
    }
    if (object->f4->f4 != 0) {
        object->f40[1] = object->f4->f4;
    }
    return func_00414088__pal(object, 0);
}
