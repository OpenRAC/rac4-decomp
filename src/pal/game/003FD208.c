/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_003FE8B0(void *, s32 **, s32);
extern s32 func_003FE928(void *, s32 *, s32, s32);
extern s32 func_003FE6F0(void *, s32, void *);

s32 func_003FD208__pal(s32 method, void *object, s32 *type)
{
    s32 *record;
    s32 result;

    result = func_003FE8B0(object, &record, 8);
    if (result == 0) {
        result = func_003FE928(object, record, type[0], type[1]);
        if (result == 0) {
            record[1] = type[1];
            result = func_003FE6F0(object, method, record);
        }
    }
    return result;
}
