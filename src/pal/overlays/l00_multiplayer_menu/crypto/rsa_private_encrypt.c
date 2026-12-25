/* cflags: @ee29 -O2 -G0 */
#include "menu_object_dispatch.h"
#include "names/pal/levels.h"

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
    object = rsa_get_method_ctx(handle);
    if (object != 0) {
        if (selector == 1) {
            status = crypto_method_private_encrypt(object, arg2, &out, 0xFFFFFFFFU, arg1, arg0, limit);
        } else {
            status = crypto_method_public_decrypt(object, arg2, &out, 0xFFFFFFFFU, arg1, arg0, limit);
        }
        if (status == 0) {
            result = out;
        }
    }
    return result;
}

/* Private-key encrypts the input with an RSA object. Returns the output length, or 0 on failure;
   padding mode 2 passes option 0x800. */
s32 rsa_private_encrypt(s32 input_len, s32 input, s32 output, s32 *rsa, s32 padding)
{
    return query_menu(input_len, input, output, rsa, padding, 1);
}

/* Public-key decrypts the input with an RSA object. Returns the output length, or 0 on failure;
   padding mode 2 passes option 0x800. */
s32 rsa_public_decrypt(s32 input_len, s32 input, s32 output, s32 *rsa, s32 padding)
{
    return query_menu(input_len, input, output, rsa, padding, 4);
}
