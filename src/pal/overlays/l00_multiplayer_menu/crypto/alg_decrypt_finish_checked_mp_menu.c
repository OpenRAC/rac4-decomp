/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_record_validation.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 func_L00_00543B88(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00543C40(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00543CF8(Node *, void *, s32 *, s32, Node *, s32);
extern s32 func_L00_00543D90(Node *, void *, s32 *, s32, Node *, s32);

/* Validates the crypto handle and the second handle, then passes all arguments on to the encrypt
   update step. Returns the first error code, or that routine's result. */
s32 alg_encrypt_update_checked_mp_menu(Node *handle, void *output, s32 *written, s32 capacity, const void *input, s32 length, Node *object_key, s32 mode)
{
    s32 result = crypto_handle_validate(handle);

    if (result != 0) {
        return result;
    }
    result = crypto_optional_handle_check_menu(object_key);
    if (result != 0) {
        return result;
    }
    return func_L00_00543B88(handle, output, written, capacity, input, length, object_key, mode);
}

/* Validates the crypto handle and the second handle, then passes all arguments on to the decrypt
   update step. Returns the first error code, or that routine's result. */
s32 alg_decrypt_update_checked_mp_menu(Node *handle, void *output, s32 *written, s32 capacity, const void *input, s32 length, Node *object_key, s32 mode)
{
    s32 result = crypto_handle_validate(handle);

    if (result != 0) {
        return result;
    }
    result = crypto_optional_handle_check_menu(object_key);
    if (result != 0) {
        return result;
    }
    return func_L00_00543C40(handle, output, written, capacity, input, length, object_key, mode);
}

/* Validates the crypto handle and the second handle, then passes all arguments on to the encrypt
   final step. Returns the first error code, or that routine's result. */
s32 alg_encrypt_finish_checked_mp_menu(Node *handle, void *output, s32 *written, s32 capacity, Node *object_key, s32 mode)
{
    s32 result = crypto_handle_validate(handle);

    if (result != 0) {
        return result;
    }
    result = crypto_optional_handle_check_menu(object_key);
    if (result != 0) {
        return result;
    }
    return func_L00_00543CF8(handle, output, written, capacity, object_key, mode);
}

/* Validates the crypto handle and the second handle, then passes all arguments on to the decrypt
   final step. Returns the first error code, or that routine's result. */
s32 alg_decrypt_finish_checked_mp_menu(Node *handle, void *output, s32 *written, s32 capacity, Node *object_key, s32 mode)
{
    s32 result = crypto_handle_validate(handle);

    if (result != 0) {
        return result;
    }
    result = crypto_optional_handle_check_menu(object_key);
    if (result != 0) {
        return result;
    }
    return func_L00_00543D90(handle, output, written, capacity, object_key, mode);
}
