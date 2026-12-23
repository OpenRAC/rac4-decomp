/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_003FE6F0(void *, s32, void *);
extern s32 func_003FE8B0(void *, void *, s32);

s32 func_00407B30__pal(s32 method, void *object, u32 *type)
{
    u32 *record;
    s32 result;

    if (type[0] > 0x10 || type[1] > 0xFF || type[2] != 0x40) {
        return 0x21D;
    }
    result = func_003FE8B0(object, &record, 0x10);
    if (result == 0) {
        record[0] = type[0];
        record[1] = type[1];
        record[2] = type[2];
        result = func_003FE6F0(object, method, record);
    }
    return result;
}
