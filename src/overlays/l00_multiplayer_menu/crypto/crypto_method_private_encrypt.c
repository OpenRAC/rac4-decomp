#include "menu_object_dispatch.h"
#include "names/levels.h"

/* Runs mode 1 of the context's method on the input, reporting the result in out. Returns the
   method's status. */
s32 crypto_method_private_encrypt(MenuDispatchObject *ctx, s32 output, s32 *out_len, u32 capacity, s32 input, s32 input_len, s32 options)
{
    return dispatch_menu(ctx, 1, output, out_len, capacity, input, input_len, options);
}
