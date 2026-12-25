/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct { u8 b[8]; } K8;
typedef struct { u8 *p; s32 z0; s32 q; s32 *n; u8 *r; s32 z1; } Args;
extern u8 D_0049E690[];
extern K8 D_004ACF80;
u8 *func_L00_0050CB68(u8 *, u8 *);
s32 func_005306A0(s32 *);
s32 crypto_handle_new(s32 *);
s32 crypto_handle_generate_and_set(s32, s32 (*)(s32 *), Args *);
s32 func_L00_00532AA8(s32, s32, void *, s32);
s32 crypto_obj_new(s32 *);
void crypto_obj_free(s32 *);
s32 crypto_obj_apply_getter(s32, s32, s32);

/* Creates a decryption object and request handle for the given method, loads the parameters and
   decryption key, and stores the handle in the output. Returns 0 or an error status. */
s32 dnas_init_decrypt_menu(s32 key_data, void *context, u8 *iv_table, s32 iv_word, s32 *info, s32 method, s32 *request_out) {
    K8 label = D_004ACF80;
    s32 object = 0;
    s32 handle = 0;
    s32 status;
    Args params;
    while ((status = crypto_obj_new(&object)) == 0
           && (status = crypto_obj_apply_getter(object, method, key_data)) == 0
           && (status = crypto_handle_new(&handle)) == 0) {
        params.p = iv_table;
        params.q = iv_word;
        params.n = info;
        params.z0 = 0;
        params.r = func_L00_0050CB68(D_0049E690, label.b);
        params.z1 = 0;
        status = crypto_handle_generate_and_set(handle, func_005306A0, &params);
        if (status == 0) {
            status = func_L00_00532AA8(handle, object, context, 0);
        }
        break;
    }
    crypto_obj_free(&object);
    *request_out = handle;
    return status;
}
