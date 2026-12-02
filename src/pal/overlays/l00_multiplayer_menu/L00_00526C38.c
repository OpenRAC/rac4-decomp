/* cflags: @ee29 -O2 -G0 */
#include "menu_object_dispatch.h"

static inline s32 query_menu(s32 arg0, s32 arg1, s32 arg2, s32 *handle, s32 mode,
                             s32 selector)
{
    s32 result;
    s32 status;
    s32 out;
    s32 limit;
    MenuDispatchObject *object;

    limit = (mode == 2) ? 0x800 : 0;
    result = 0;
    object = func_L00_00526A08(handle);
    if (object != 0) {
        if (selector == 1) {
            status = func_L00_0051EC00(object, arg2, &out, 0xFFFFFFFFU, arg1, arg0, limit);
        } else {
            status = func_L00_0051F150(object, arg2, &out, 0xFFFFFFFFU, arg1, arg0, limit);
        }
        if (status == 0) {
            result = out;
        }
    }
    return result;
}

s32 func_L00_00526C38(s32 arg0, s32 arg1, s32 arg2, s32 *handle, s32 mode)
{
    return query_menu(arg0, arg1, arg2, handle, mode, 1);
}

s32 func_L00_00526CD0(s32 arg0, s32 arg1, s32 arg2, s32 *handle, s32 mode)
{
    return query_menu(arg0, arg1, arg2, handle, mode, 4);
}
