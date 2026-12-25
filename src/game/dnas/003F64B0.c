/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern u8 *func_003F6470(u8 *mask, u8 *identifier);
typedef struct { s32 w[2]; } DnasInitEncryptView;
typedef struct {
    s32 provider;
    s32 reserved;
    s32 mode;
    s32 params;
    s32 label;
    s32 flags;
} DnasInitEncryptView2;
extern DnasInitEncryptView D_003CF358 __attribute__((section(".data")));
extern u8 D_003CA128[];
extern s32 D_003FCEC0[];
extern s32 crypto_obj_new(s32 *);
extern s32 func_003FF7F0(s32, void *, s32);
extern s32 crypto_handle_new(s32 *);
extern s32 crypto_handle_generate_and_set(s32, void *, DnasInitEncryptView2 *);
extern s32 alg_load_encrypt_key_checked(s32, s32, void *, s32);
extern void crypto_obj_free(s32 *);

/* Set up an encryption context for key_data, key_type and the selected
 * algorithm parameters. Store it in output and return the library status. */
s32 func_003F64B0(s32 key_data, void *algorithm, s32 provider, s32 mode, s32 *params, void *key_type, s32 *output) {
    DnasInitEncryptView label = D_003CF358;
    DnasInitEncryptView2 info;
    s32 key_handle = 0;
    s32 context = 0;
    s32 ret;

    while ((ret = crypto_obj_new(&key_handle)) == 0 && (ret = func_003FF7F0(key_handle, key_type, key_data)) == 0
           && (ret = crypto_handle_new(&context)) == 0) {
        info.provider = provider;
        info.reserved = 0;
        info.mode = mode;
        info.params = (s32)params;
        info.label = (s32)func_003F6470((u8 *)D_003CA128, (u8 *)&label);
        info.flags = 0;
        ret = crypto_handle_generate_and_set(context, D_003FCEC0, &info);
        if (ret == 0) {
            ret = alg_load_encrypt_key_checked(context, key_handle, algorithm, 0);
        }
        break;
    }
    crypto_obj_free(&key_handle);
    *output = context;
    return ret;
}
