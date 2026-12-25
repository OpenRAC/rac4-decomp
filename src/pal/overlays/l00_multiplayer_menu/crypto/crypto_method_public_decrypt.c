/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "menu_object_dispatch.h"
#include "names/pal/levels.h"

/* Runs mode 4 of the context's method on the input, reporting the result in out. Returns the
   method's status. */
s32 crypto_method_public_decrypt(MenuDispatchObject *ctx, s32 output, s32 *out_len, u32 capacity, s32 input, s32 input_len, s32 options) {
    return dispatch_menu(ctx, 4, output, out_len, capacity, input, input_len, options);
}

/* Runs mode 3 of the context's method on the input, reporting the result in out. Returns the
   method's status. */
s32 crypto_method_public_encrypt(MenuDispatchObject *ctx, s32 output, s32 *out_len, u32 capacity, s32 input, s32 input_len, s32 options) {
    return dispatch_menu(ctx, 3, output, out_len, capacity, input, input_len, options);
}

/* Runs mode 2 of the context's method on the input, reporting the result in out. Returns the
   method's status. */
s32 crypto_method_private_decrypt(MenuDispatchObject *ctx, s32 output, s32 *out_len, u32 capacity, s32 input, s32 input_len, s32 options) {
    return dispatch_menu(ctx, 2, output, out_len, capacity, input, input_len, options);
}

/* Runs mode 6 of the context's method on the input, reporting the result in out. Returns the
   method's status. */
s32 crypto_method_agree(MenuDispatchObject *ctx, s32 output, s32 *out_len, u32 capacity, s32 input, s32 input_len, s32 options) {
    return dispatch_menu(ctx, 6, output, out_len, capacity, input, input_len, options);
}
