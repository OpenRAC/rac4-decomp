/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* OpenRAC/rac3-decomp references: func_L39_004DC2D0, func_L39_004DC3F0, func_L39_004DC510, func_L39_004DC630. */
#include "menu_object_dispatch.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x1C];
    MenuDispatchObject *dispatch;
} MenuCallbackContext;

/* Passes the input to the RSA method's public encrypt entry with padding mode -1 and returns its
   status. */
s32 crypto_rsa_public_encrypt(MenuCallbackContext *context, s32 first, s32 second, s32 selector, s32 *out)
{
    return crypto_method_public_encrypt(context->dispatch, selector, out, 0xFFFFFFFFU, first, second, 0);
}

s32 crypto_rsa_public_decrypt(MenuCallbackContext *context, s32 first, s32 second, s32 selector, s32 *out)
{
    return crypto_method_public_decrypt(context->dispatch, selector, out, 0xFFFFFFFFU, first, second, 0);
}

s32 crypto_rsa_private_encrypt(MenuCallbackContext *context, s32 first, s32 second, s32 selector, s32 *out)
{
    return crypto_method_private_encrypt(context->dispatch, selector, out, 0xFFFFFFFFU, first, second, 0);
}

/* Passes the input to the RSA method's private decrypt entry with padding mode -1 and returns
   its status. */
s32 crypto_rsa_private_decrypt(MenuCallbackContext *context, s32 first, s32 second, s32 selector, s32 *out)
{
    return crypto_method_private_decrypt(context->dispatch, selector, out, 0xFFFFFFFFU, first, second, 0);
}
