/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { void *p; void *q; s32 w; } Iv;
typedef struct { s32 a; s32 b; } Pair;
typedef struct { s32 p; s32 n; } Param;
typedef struct { u8 *label; s32 *bits; u8 *salt; Param *param; u8 *seed; s32 flags; } Info;

extern u8 dnas_encrypt_length_attribute_name[];
extern u8 dnas_encrypt_parameter_attribute_name[];
extern u8 dnas_encrypt_empty_attribute_name[];
extern Iv dnas_encrypt_algorithm;
extern u8 dnas_cipher_name_mask[];
extern u8 *dnas_unmask_name(u8 *, u8 *);
extern s32 crypto_obj_new(s32 *);
extern void byte_key_type_get(void);
extern s32 crypto_obj_init_with_type(s32, void *, Pair *);
extern s32 crypto_handle_new(s32 *);
extern void dnas_get_cipher_method(void);
extern s32 crypto_handle_generate_and_set(s32, void *, Info *);
extern s32 alg_load_encrypt_key_checked(s32, s32, void *, s32);
extern s32 alg_encrypt_update_checked(s32, s32, s32 *, s32, s32, s32, s32, s32);
extern s32 alg_encrypt_finish_checked(s32, s32, s32 *, s32, s32, s32);
extern void crypto_obj_free(s32 *);
extern void crypto_handle_free(s32 *);

/* Sets up an encryption context from the key data and encrypts block_count blocks of 16 bytes from input to
   output with the IV iv_data. Returns 0 or a library error code. */
s32 dnas_cipher_encrypt(s32 input, s32 key_data, s32 output, s32 iv_data, s32 block_count, s32 key_size) {
    u8 name[8];
    u8 salt[8];
    u8 seed[8];
    Iv iv;
    Pair key;
    Param param;
    Info info;
    s32 bits;
    s32 written;
    s32 final_written;
    s32 key_object;
    s32 context;
    s32 result;

    __builtin_memcpy(name, dnas_encrypt_length_attribute_name, 8);
    __builtin_memcpy(salt, dnas_encrypt_parameter_attribute_name, 8);
    __builtin_memcpy(seed, dnas_encrypt_empty_attribute_name, 8);
    iv = dnas_encrypt_algorithm;
    key_object = 0;
    context = 0;
    while ((result = crypto_obj_new(&key_object)) == 0) {
        key.b = key_size;
        key.a = key_data;
        if ((result = crypto_obj_init_with_type(key_object, (void *)byte_key_type_get, &key)) != 0) {
            break;
        }
        if ((result = crypto_handle_new(&context)) != 0) {
            break;
        }
        param.p = iv_data;
        bits = 0x14;
        param.n = 0x10;
        info.label = dnas_unmask_name(dnas_cipher_name_mask, name);
        info.bits = &bits;
        info.salt = dnas_unmask_name(dnas_cipher_name_mask, salt);
        info.param = &param;
        info.seed = dnas_unmask_name(dnas_cipher_name_mask, seed);
        info.flags = 0;
        result = crypto_handle_generate_and_set(context, (void *)dnas_get_cipher_method, &info);
        if (result == 0) {
            result = alg_load_encrypt_key_checked(context, key_object, &iv, 0);
            if (result == 0) {
                result = alg_encrypt_update_checked(context, output, &written, block_count * 16, input, block_count * 16, 0, 0);
                if (result == 0) {
                    result = alg_encrypt_finish_checked(context, output + written, &final_written, block_count * 16 - written, 0, 0);
                }
            }
        }
        break;
    }
    crypto_obj_free(&key_object);
    crypto_handle_free(&context);
    return result;
}
