/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0x30];
    void *f30;
    u32 f34;
    s32 f38;
    u32 f3C;
} Object;

extern s32 func_0040A0E8(Object *, u32 *);
extern void func_00403308(void *, s32, u32);
extern void *func_004033D0(void *, u32);

s32 func_00414088__pal(Object *object, s32 trim)
{
    u32 size;
    s32 result;
    void *data;

    result = func_0040A0E8(object, &size);
    if (result != 0) {
        return result;
    }
    if (size < 0xC) {
        return 0x217;
    }
    object->f3C = trim ? size - 0xB : size;
    object->f38 = 0;
    func_00403308(object->f30, 0, object->f34);
    data = func_004033D0(object->f30, size);
    object->f30 = data;
    if (data == NULL) {
        object->f34 = 0;
        return 0x206;
    }
    object->f34 = size;
    return 0;
}
