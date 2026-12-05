#ifndef RAC4_MENU_OBJECT_DISPATCH_H
#define RAC4_MENU_OBJECT_DISPATCH_H

#include "common.h"

typedef struct MenuDispatchObject MenuDispatchObject;

typedef struct {
    u8 pad00[0xC];
    s32 (*dispatch)(MenuDispatchObject *, s32, s32, s32 *, u32, s32, s32, s32);
} MenuDispatchMethods;

struct MenuDispatchObject {
    MenuDispatchMethods *methods;
};

static inline s32 dispatch_menu(MenuDispatchObject *object, s32 selector,
                                s32 arg1, s32 *out, u32 arg3, s32 arg4, s32 arg5, s32 arg6)
{
    return object->methods->dispatch(object, selector, arg1, out, arg3, arg4, arg5, arg6);
}

void *func_L00_00526A08(s32 *handle);
s32 func_L00_0051EC00(MenuDispatchObject *object, s32 arg1, s32 *out, u32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 func_L00_0051F150(MenuDispatchObject *object, s32 arg1, s32 *out, u32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 func_L00_0051F1A0(MenuDispatchObject *object, s32 arg1, s32 *out, u32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 func_L00_0051F1F0(MenuDispatchObject *object, s32 arg1, s32 *out, u32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 func_L00_0051F270(MenuDispatchObject *object, s32 arg1, s32 *out, u32 arg3, s32 arg4, s32 arg5, s32 arg6);

#endif
