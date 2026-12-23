/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* OpenRAC/rac3-decomp references: func_L39_004DC2D0, func_L39_004DC3F0, func_L39_004DC510, func_L39_004DC630. */
#include "menu_object_dispatch.h"

typedef struct {
    u8 pad00[0x1C];
    MenuDispatchObject *dispatch;
} MenuCallbackContext;

s32 func_L00_005185D0(MenuCallbackContext *context, s32 first, s32 second, s32 selector, s32 *out)
{
    return func_L00_0051F1A0(context->dispatch, selector, out, 0xFFFFFFFFU, first, second, 0);
}

s32 func_L00_005186F0(MenuCallbackContext *context, s32 first, s32 second, s32 selector, s32 *out)
{
    return func_L00_0051F150(context->dispatch, selector, out, 0xFFFFFFFFU, first, second, 0);
}

s32 func_L00_00518810(MenuCallbackContext *context, s32 first, s32 second, s32 selector, s32 *out)
{
    return func_L00_0051EC00(context->dispatch, selector, out, 0xFFFFFFFFU, first, second, 0);
}

s32 func_L00_00518930__pal(MenuCallbackContext *context, s32 first, s32 second, s32 selector, s32 *out)
{
    return func_L00_0051F1F0(context->dispatch, selector, out, 0xFFFFFFFFU, first, second, 0);
}
