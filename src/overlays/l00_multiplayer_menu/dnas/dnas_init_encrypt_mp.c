/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D14E0 (src/levels/39_multiplayer_menu/L39_004D14C8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 provider;
    s32 reserved;
    s32 mode;
    s32 params;
    s32 label;
    s32 flags;
} CipherParams;
typedef struct {
    u8 bytes[8];
} AlgorithmName;

extern AlgorithmName dnas_context_label_name_mp __attribute__((section(".data")));
extern u8 dnas_identifier_mask_mp[];
extern s32 crypto_get_cipher_param_methods();
extern s32 dnas_mix_identifier_mp_menu_2(void *, void *);
extern s32 crypto_handle_generate_and_set(s32, void *, void *);
extern s32 alg_load_encrypt_key_checked_mp_menu(s32, s32, s32, s32);
extern s32 crypto_obj_new(s32 *);
extern s32 crypto_obj_apply_getter(s32, s32, s32);
extern s32 crypto_handle_new(s32 *);
extern void crypto_obj_free(s32 *);

/* Initialize encryption with key_data and key_type under the selected algorithm parameters.
   Store the context in output and return the status. */
s32 dnas_init_encrypt_mp(s32 key_data, s32 algorithm, s32 provider, s32 mode, s32 params, s32 key_type, s32 *output) {
    AlgorithmName label;
    CipherParams info;
    s32 key_handle;
    s32 context;
    s32 ret;

    label = dnas_context_label_name_mp;
    key_handle = 0;
    context = 0;
    while ((ret = crypto_obj_new(&key_handle)) == 0
           && (ret = crypto_obj_apply_getter(key_handle, key_type, key_data)) == 0
           && (ret = crypto_handle_new(&context)) == 0) {
        info.provider = provider;
        info.reserved = 0;
        info.mode = mode;
        info.params = params;
        info.label = dnas_mix_identifier_mp_menu_2(dnas_identifier_mask_mp, &label);
        info.flags = 0;
        ret = crypto_handle_generate_and_set(context, crypto_get_cipher_param_methods, &info);
        if (ret == 0) {
            ret = alg_load_encrypt_key_checked_mp_menu(context, key_handle, algorithm, 0);
        }
        break;
    }
    crypto_obj_free(&key_handle);
    *output = context;
    return ret;
}
