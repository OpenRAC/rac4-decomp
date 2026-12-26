/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004F6BF0. */
#include "common.h"
#include "names/pal/game.h"

typedef struct CryptoHandle { u8 pad[0x30]; s32 *a; struct CryptoHandle *b; } CryptoHandle;
s32 crypto_handle_validate(CryptoHandle *);
s32 crypto_handle_check(void *);
s32 alg_obj_call_method_1c(void *, void *, void *, void *, void *, void *);

/* Checks the context and the extra argument, then finishes the decryption with
   `alg_obj_call_method_1c`. Returns the first error or that function's result. */
s32 alg_decrypt_finish_checked(void *a0, void *output, void *written, void *capacity, void *argument, void *mode) {
    s32 r;

    r = crypto_handle_validate(a0);
    if (r != 0) {
        return r;
    }
    r = crypto_handle_check(argument);
    if (r != 0) {
        return r;
    }
    return alg_obj_call_method_1c(a0, output, written, capacity, argument, mode);
}
