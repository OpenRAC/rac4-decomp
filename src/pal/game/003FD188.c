/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_003FE8B0(void *, void **, s32);
extern void func_00403330(void *, void *, s32);
extern s32 func_003FE6F0(void *, s32, void *);

s32 func_003FD188__pal(s32 method, void *object, void *source)
{
    void *record;
    s32 result;

    result = func_003FE8B0(object, &record, 4);
    if (result == 0) {
        func_00403330(record, source, 4);
        result = func_003FE6F0(object, method, record);
    }
    return result;
}
