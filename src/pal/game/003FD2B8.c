/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_003FE8B0(void *, u32 **, s32);
extern s32 func_003FE6F0(void *, s32, void *);

s32 func_003FD2B8__pal(s32 method, void *object, u32 *value)
{
    u32 *record;
    s32 result;

    if (*value > 0x400) {
        return 0x201;
    }
    result = func_003FE8B0(object, &record, 4);
    if (result != 0) {
        return result;
    }
    *record = *value;
    return func_003FE6F0(object, method, record);
}
