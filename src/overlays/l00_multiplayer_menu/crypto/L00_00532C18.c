/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* C from the PAL source L00_00533118 (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "pal/menu_record_validation.h"
#include "names/game.h"

extern s32 func_L00_00543B88(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00543C40(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00543890(Node *, void *, s32 *, s32, Node *, s32);
extern s32 func_L00_00543D90(Node *, void *, s32 *, s32, Node *, s32);



/* Validates the crypto handle and the second handle, then passes all arguments on to the decrypt
   final step. Returns the first error code, or that routine's result. */
s32 func_L00_00532C18(Node *handle, void *output, s32 *written, s32 capacity, Node *object_key, s32 mode)
{
    s32 result = crypto_handle_validate(handle);

    if (result != 0) {
        return result;
    }
    result = func_L00_00530E10(object_key);
    if (result != 0) {
        return result;
    }
    return func_L00_00543890(handle, output, written, capacity, object_key, mode);
}
