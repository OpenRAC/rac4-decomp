/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_record_validation.h"
#include "names/game.h"
extern s32 crypto_handle_check(Node *node);

extern s32 alg_obj_call_method_18(Node *, void *, s32 *, s32, Node *, s32);

/* Checks the context and the extra argument, then finishes the encryption. */
s32 alg_encrypt_finish_checked(Node *context, void *output, s32 *written, s32 capacity, Node *argument, s32 mode)
{
    s32 result = crypto_handle_validate(context);

    if (result != 0) {
        return result;
    }
    result = crypto_handle_check(argument);
    if (result != 0) {
        return result;
    }
    return alg_obj_call_method_18(context, output, written, capacity, argument, mode);
}
