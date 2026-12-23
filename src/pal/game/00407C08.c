/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_003FE6F0(void *, s32, void *);
extern s32 func_003FE8B0(void *, void *, s32);

s32 func_00407C08__pal(s32 method, void *object)
{
    s32 *record;
    s32 result;

    result = func_003FE8B0(object, &record, 4);
    if (result == 0) {
        *record = 0x10;
        result = func_003FE6F0(object, method, record);
    }
    return result;
}
