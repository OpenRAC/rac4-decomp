/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0x24];
    char f24[4];
} Object;

extern void func_00408E40__pal(void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_004090A0__pal(Object *, s32);

s32 func_00408370__pal(Object *object, s32 arg1)
{
    func_00408E40__pal(object->f24, 0, 0, 0, 0, 0, 0, 0);
    return func_004090A0__pal(object, arg1);
}
