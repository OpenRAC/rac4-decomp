/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
/* US donor: src/overlays/l00_multiplayer_menu/crypto/alg_encrypt_update_checked_mp_menu.c at 685e3d9f. */

#include "pal/menu_record_validation.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 func_L00_00543B88(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00543740(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00543CF8(Node *, void *, s32 *, s32, Node *, s32);
extern s32 func_L00_00543D90(Node *, void *, s32 *, s32, Node *, s32);

/* Validates the crypto handle and the second handle, then passes all arguments on to the decrypt
   update step. Returns the first error code, or that routine's result. */
s32 alg_decrypt_update_checked_mp_menu(Node *handle, void *output, s32 *written, s32 capacity, const void *input, s32 length, Node *object_key, s32 mode) {
    s32 result = crypto_handle_validate(handle);

    if (result != 0) {
        return result;
    }
    result = crypto_optional_handle_check_menu(object_key);
    if (result != 0) {
        return result;
    }
    return func_L00_00543740(handle, output, written, capacity, input, length, object_key, mode);
}
