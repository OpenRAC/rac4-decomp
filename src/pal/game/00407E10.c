/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern char D_003CD0B8[];
extern s32 func_003FE6F0(void *, s32, void *);
extern s32 func_003FE8B0(void *, void *, s32);
extern s32 func_003FE928(void *, s32 *, s32, s32);
extern s32 func_004070B8();

s32 func_00407E10__pal(s32 method, void *object, s32 *type)
{
    s32 *record;
    s32 *link;
    s32 result;

    result = func_003FE8B0(object, &record, 0xC);
    if (result != 0) {
        return result;
    }
    result = func_003FE928(object, record, type[0], type[1]);
    if (result != 0) {
        return result;
    }
    record[1] = type[1];
    record[2] = type[2];
    result = func_003FE8B0(object, &link, 8);
    if (result != 0) {
        return result;
    }
    link[0] = (s32)record;
    link[1] = (s32)func_004070B8;
    result = func_003FE6F0(object, (s32)D_003CD0B8, link);
    if (result != 0) {
        return result;
    }
    return func_003FE6F0(object, method, record);
}
