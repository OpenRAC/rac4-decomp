/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/game.h"

s32 alg_load_encrypt_key(Request *, PalRecordObject *, s32, s32);
/* Checks the context and key object, then loads the key for encryption with `alg_load_encrypt_key`. */
s32 alg_load_encrypt_key_checked(Request *context, PalRecordObject *key_object, s32 iv, s32 flags) {
    s32 result = crypto_handle_validate(context);
    if (result != 0) {
        return result;
    }
    result = crypto_obj_validate_resident(key_object);
    if (result != 0) {
        return result;
    }
    return alg_load_encrypt_key(context, key_object, iv, flags);
}
