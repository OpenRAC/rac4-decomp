/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct CryptoHandle { u8 pad[0x30]; s32 *a; struct CryptoHandle *b; } CryptoHandle;
s32 crypto_handle_validate(CryptoHandle *);
s32 crypto_handle_check(void *);
s32 alg_obj_call_method_1c(void *, void *, void *, void *, void *, void *);

/* Checks the context and the extra argument, then finishes the decryption with `alg_obj_call_method_1c`.
   Returns the first error or that function's result. */
s32 alg_decrypt_finish_checked(void *context, void *output, void *written, void *capacity, void *argument, void *mode) {
    s32 result;

    result = crypto_handle_validate(context);
    if (result != 0) {
        return result;
    }
    result = crypto_handle_check(argument);
    if (result != 0) {
        return result;
    }
    return alg_obj_call_method_1c(context, output, written, capacity, argument, mode);
}
