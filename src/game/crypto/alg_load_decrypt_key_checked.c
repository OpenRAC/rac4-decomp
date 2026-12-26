/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/game.h"

s32 alg_load_decrypt_key(Request *, PalRecordObject *, const void *, s32);
/* Checks the context and key object, then loads the key for decryption with `alg_load_decrypt_key`. */
s32 alg_load_decrypt_key_checked(Request *context, PalRecordObject *key_object, const void *iv, s32 flags) {
    s32 result = crypto_handle_validate(context);
    if (result != 0) {
        return result;
    }
    result = crypto_obj_validate_resident(key_object);
    if (result != 0) {
        return result;
    }
    return alg_load_decrypt_key(context, key_object, iv, flags);
}
