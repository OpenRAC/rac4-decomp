/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "menu_object_dispatch.h"

s32 func_L00_0051F150(MenuDispatchObject *object, s32 arg1, s32 *out, u32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    return dispatch_menu(object, 4, arg1, out, arg3, arg4, arg5, arg6);
}

s32 func_L00_0051F1A0(MenuDispatchObject *object, s32 arg1, s32 *out, u32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    return dispatch_menu(object, 3, arg1, out, arg3, arg4, arg5, arg6);
}

s32 func_L00_0051F1F0(MenuDispatchObject *object, s32 arg1, s32 *out, u32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    return dispatch_menu(object, 2, arg1, out, arg3, arg4, arg5, arg6);
}

s32 func_L00_0051F270(MenuDispatchObject *object, s32 arg1, s32 *out, u32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    return dispatch_menu(object, 6, arg1, out, arg3, arg4, arg5, arg6);
}
