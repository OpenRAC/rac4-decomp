/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

s32 crypto_handle_validate(s32);
s32 crypto_ctx_set_method(s32, s32, s32);
/* Checks the handle, asks the callback for a method and sets it on the handle with params. Returns
   the handle's error, 0x213 when the callback fails, or the result of setting the method. */
s32 crypto_handle_generate_and_set(s32 handle, s32 (*get_method)(s32 *), s32 params) {
    s32 method;
    s32 result = crypto_handle_validate(handle);
    if (result != 0) {
        return result;
    }
    if (get_method(&method) != 0) {
        return 0x213;
    }
    return crypto_ctx_set_method(handle, method, params);
}
