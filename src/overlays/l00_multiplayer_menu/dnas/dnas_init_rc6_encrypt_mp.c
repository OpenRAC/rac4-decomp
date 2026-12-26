/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { u8 bytes[8]; } AlgorithmName;
typedef struct { s32 w[3]; } AlgorithmWords;
typedef struct { s32 key; s32 provider; } KeyParams;
typedef struct { void *algorithm; s32 size; } CipherParams;
typedef struct { s32 name; void *value; } Attribute;

extern AlgorithmName dnas_rc6_encrypt_rounds_name_mp __attribute__((section(".data")));
extern AlgorithmName dnas_rc6_encrypt_block_param_name_mp __attribute__((section(".data")));
extern AlgorithmName dnas_rc6_encrypt_third_name_mp __attribute__((section(".data")));
extern AlgorithmWords dnas_rc6_encrypt_key_algorithm_mp __attribute__((section(".data")));
extern u8 dnas_attribute_name_mask_mp[];
extern s32 dnas_unmask_attribute_name_mp(u8 *, void *);
extern s32 crypto_get_bytes_param_methods();
extern s32 crypto_get_cipher_param_methods();
extern s32 crypto_obj_new(s32 *);
extern s32 crypto_obj_init_with_type(s32, void *, void *);
extern s32 crypto_handle_new(s32 *);
extern s32 crypto_handle_generate_and_set(s32, void *, void *);
extern s32 alg_load_encrypt_key_checked_mp_menu(s32, s32, void *, s32);
extern void crypto_obj_free(s32 *);

/* Initialize a cipher context with key_data under the given algorithm, store it in
 * output and return the status. */
s32 dnas_init_rc6_encrypt_mp(s32 key_data, void *algorithm, s32 provider, s32 *output) {
    AlgorithmName name0;
    AlgorithmName name1;
    AlgorithmName name2;
    AlgorithmWords words;
    KeyParams key;
    CipherParams cipher;
    Attribute attrs[3];
    s32 length;
    s32 key_handle;
    s32 context;
    s32 ret;

    name0 = dnas_rc6_encrypt_rounds_name_mp;
    name1 = dnas_rc6_encrypt_block_param_name_mp;
    name2 = dnas_rc6_encrypt_third_name_mp;
    words = dnas_rc6_encrypt_key_algorithm_mp;
    key_handle = 0;
    context = 0;
    while ((ret = crypto_obj_new(&key_handle)) == 0
           && (key.provider = provider, key.key = key_data, ret = crypto_obj_init_with_type(key_handle, crypto_get_bytes_param_methods, &key)) == 0
           && (ret = crypto_handle_new(&context)) == 0) {
        cipher.algorithm = algorithm;
        cipher.size = 16;
        length = 20;
        attrs[0].name = dnas_unmask_attribute_name_mp(dnas_attribute_name_mask_mp, &name0);
        attrs[0].value = &length;
        attrs[1].name = dnas_unmask_attribute_name_mp(dnas_attribute_name_mask_mp, &name1);
        attrs[1].value = &cipher;
        attrs[2].name = dnas_unmask_attribute_name_mp(dnas_attribute_name_mask_mp, &name2);
        attrs[2].value = 0;
        ret = crypto_handle_generate_and_set(context, crypto_get_cipher_param_methods, attrs);
        if (ret == 0) {
            ret = alg_load_encrypt_key_checked_mp_menu(context, key_handle, &words, 0);
        }
        break;
    }
    crypto_obj_free(&key_handle);
    *output = context;
    return ret;
}
