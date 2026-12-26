/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* C from the PAL source L00_00533118 (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "pal/menu_record_validation.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 func_L00_00543B88(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00543C40(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_005437F8(Node *, void *, s32 *, s32, Node *, s32);
extern s32 func_L00_00543D90(Node *, void *, s32 *, s32, Node *, s32);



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
    return func_L00_005437F8(handle, output, written, capacity, object_key, mode);
}
