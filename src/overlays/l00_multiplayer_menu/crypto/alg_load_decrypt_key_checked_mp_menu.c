/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Obj Obj;
s32 crypto_handle_validate(Obj *);
s32 crypto_obj_validate(Obj *);
s32 func_L00_005435C8(Obj *, Obj *, s32, s32);
/* Validates the crypto handle and the crypto object, then passes all arguments on to the decrypt
   key loading step. Returns the first error code, or that routine's result. */
s32 alg_load_decrypt_key_checked_mp_menu(Obj *handle, Obj *object_key, s32 arg2, s32 arg3) {
    s32 r = crypto_handle_validate(handle);
    if (r != 0) {
        return r;
    }
    r = crypto_obj_validate(object_key);
    if (r != 0) {
        return r;
    }
    return func_L00_005435C8(handle, object_key, arg2, arg3);
}
