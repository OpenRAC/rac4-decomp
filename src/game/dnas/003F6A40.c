/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/game.h"
typedef struct { u8 *p; s32 z0; s32 q; s32 *n; u8 *r; s32 z1; } Args;
extern u8 D_003CA128[];
extern MenuTransferKey D_003CF3E0;
s32 func_003FCEC0(s32 *);
/* Creates a key object from key_init and key_data and a cipher context from the given
   parameters, loads the key for decryption with iv and returns the context in *out. Returns 0 or
   a library error code. */
s32 func_003F6A40(const void *key_data, const void *iv, u8 *a2, s32 a3, s32 *t0, MenuTransferInit key_init, Request **context_out) {
    MenuTransferKey mask_key = D_003CF3E0;
    PalRecordObject *key_object = 0;
    Request *context = 0;
    s32 result;
    Args params;
    while ((result = crypto_obj_new(&key_object)) == 0
           && (result = func_003FF7F0(key_object, key_init, key_data)) == 0
           && (result = crypto_handle_new(&context)) == 0) {
        params.p = a2;
        params.q = a3;
        params.n = t0;
        params.z0 = 0;
        params.r = func_003F6470(D_003CA128, mask_key.bytes);
        params.z1 = 0;
        result = crypto_handle_generate_and_set((s32)context, func_003FCEC0, (s32)&params);
        if (result == 0) {
            result = alg_load_decrypt_key_checked(context, key_object, iv, 0);
        }
        break;
    }
    crypto_obj_free(&key_object);
    *context_out = context;
    return result;
}
