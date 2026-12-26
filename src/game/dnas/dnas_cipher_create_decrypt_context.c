/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u8 bytes[8]; } AlgorithmName;
typedef struct { s32 w[3]; } AlgorithmWords;
typedef struct { s32 key; s32 provider; } KeyParams;
typedef struct { void *algorithm; s32 size; } CipherParams;
typedef struct { s32 name; void *value; } Attribute;

extern AlgorithmName dnas_decrypt_context_length_attribute_name __attribute__((section(".data")));
extern AlgorithmName dnas_decrypt_context_cipher_attribute_name __attribute__((section(".data")));
extern AlgorithmName dnas_decrypt_context_empty_attribute_name __attribute__((section(".data")));
extern AlgorithmWords dnas_decrypt_context_algorithm __attribute__((section(".data")));
extern u8 dnas_cipher_name_mask[];
extern s32 dnas_unmask_name(u8 *, void *);
extern s32 byte_key_type_get();
extern s32 dnas_get_cipher_method();
extern s32 crypto_obj_new(s32 *);
extern s32 crypto_obj_init_with_type(s32, void *, void *);
extern s32 crypto_handle_new(s32 *);
extern s32 crypto_handle_generate_and_set(s32, void *, void *);
extern s32 alg_load_decrypt_key_checked(s32, s32, void *, s32);
extern void crypto_obj_free(s32 *);

/* Initialize a cipher context with key_data under the given algorithm, store it in
 * output and return the status. */
s32 dnas_cipher_create_decrypt_context(s32 key_data, void *algorithm, s32 provider, s32 *output) {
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

    name0 = dnas_decrypt_context_length_attribute_name;
    name1 = dnas_decrypt_context_cipher_attribute_name;
    name2 = dnas_decrypt_context_empty_attribute_name;
    words = dnas_decrypt_context_algorithm;
    key_handle = 0;
    context = 0;
    while ((ret = crypto_obj_new(&key_handle)) == 0
           && (key.provider = provider, key.key = key_data, ret = crypto_obj_init_with_type(key_handle, byte_key_type_get, &key)) == 0
           && (ret = crypto_handle_new(&context)) == 0) {
        cipher.algorithm = algorithm;
        cipher.size = 16;
        length = 20;
        attrs[0].name = dnas_unmask_name(dnas_cipher_name_mask, &name0);
        attrs[0].value = &length;
        attrs[1].name = dnas_unmask_name(dnas_cipher_name_mask, &name1);
        attrs[1].value = &cipher;
        attrs[2].name = dnas_unmask_name(dnas_cipher_name_mask, &name2);
        attrs[2].value = 0;
        ret = crypto_handle_generate_and_set(context, dnas_get_cipher_method, attrs);
        if (ret == 0) {
            ret = alg_load_decrypt_key_checked(context, key_handle, &words, 0);
        }
        break;
    }
    crypto_obj_free(&key_handle);
    *output = context;
    return ret;
}
