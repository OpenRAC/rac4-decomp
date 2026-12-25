/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "menu_object_dispatch.h"
#include "names/levels.h"

s32 func_L00_0051F150(MenuDispatchObject *object, s32 arg1, s32 *out, u32 arg3, s32 arg4, s32 arg5, s32 arg6);

s32 func_L00_0051F1A0(MenuDispatchObject *object, s32 arg1, s32 *out, u32 arg3, s32 arg4, s32 arg5, s32 arg6);

s32 func_L00_0051F1F0(MenuDispatchObject *object, s32 arg1, s32 *out, u32 arg3, s32 arg4, s32 arg5, s32 arg6);

/* Runs mode 6 of the context's method on the input, reporting the result in out. Returns the
   method's status. */
s32 crypto_method_agree(MenuDispatchObject *ctx, s32 output, s32 *out_len, u32 capacity, s32 input, s32 input_len, s32 options) {
    return dispatch_menu(ctx, 6, output, out_len, capacity, input, input_len, options);
}
