/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_003FE8B0(void *, void **, s32);
extern void func_L00_00533320(void *, void *, s32);
extern s32 func_003FE6F0(void *, s32, void *);

s32 func_L00_00530968(s32 method, void *object, void *source)
{
    void *record;
    s32 result;

    result = func_003FE8B0(object, &record, 4);
    if (result == 0) {
        func_L00_00533320(record, source, 4);
        result = func_003FE6F0(object, method, record);
    }
    return result;
}
