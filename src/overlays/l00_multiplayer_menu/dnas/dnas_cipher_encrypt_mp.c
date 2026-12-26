/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { void *p; void *q; s32 w; } Iv;
typedef struct { s32 a; s32 b; } Pair;
typedef struct { s32 p; s32 n; } Param;
typedef struct { u8 *label; s32 *bits; u8 *salt; Param *param; u8 *seed; s32 flags; } Info;

extern u8 dnas_encrypt_rounds_attribute_name_mp[];
extern u8 dnas_encrypt_iv_attribute_name_mp[];
extern u8 dnas_encrypt_third_attribute_name_mp[];
extern Iv dnas_encrypt_cipher_algorithm_mp;
extern u8 dnas_attribute_name_mask_mp_l00[];
extern u8 *dnas_unmask_attribute_name_mp(u8 *, u8 *);
extern s32 crypto_obj_new(s32 *);
extern void crypto_get_bytes_param_methods(void);
extern s32 crypto_obj_init_with_type(s32, void *, Pair *);
extern s32 crypto_handle_new(s32 *);
extern void crypto_get_cipher_param_methods(void);
extern s32 crypto_handle_generate_and_set(s32, void *, Info *);
extern s32 alg_load_encrypt_key_checked_mp_menu(s32, s32, void *, s32);
extern s32 alg_encrypt_update_checked_mp_menu(s32, s32, s32 *, s32, s32, s32, s32, s32);
extern s32 alg_encrypt_finish_checked_mp_menu(s32, s32, s32 *, s32, s32, s32);
extern void crypto_obj_free(s32 *);
extern void crypto_handle_free(s32 *);

/* Encrypts blocks of 16 bytes from input to output with the key and IV: builds a key object and
   a cipher context, runs update and finish, frees both and returns 0 or an error code. */
s32 dnas_cipher_encrypt_mp(s32 input, s32 cipher_key, s32 output, s32 init_vector, s32 blocks, s32 key_size) {
    u8 name[8];
    u8 salt[8];
    u8 seed[8];
    Iv iv;
    Pair key_blob;
    Param iv_blob;
    Info info;
    s32 bits;
    s32 written;
    s32 final_written;
    s32 key_object;
    s32 cipher;
    s32 ret;

    __builtin_memcpy(name, dnas_encrypt_rounds_attribute_name_mp, 8);
    __builtin_memcpy(salt, dnas_encrypt_iv_attribute_name_mp, 8);
    __builtin_memcpy(seed, dnas_encrypt_third_attribute_name_mp, 8);
    iv = dnas_encrypt_cipher_algorithm_mp;
    key_object = 0;
    cipher = 0;
    while ((ret = crypto_obj_new(&key_object)) == 0) {
        key_blob.b = key_size;
        key_blob.a = cipher_key;
        if ((ret = crypto_obj_init_with_type(key_object, (void *)crypto_get_bytes_param_methods, &key_blob)) != 0) {
            break;
        }
        if ((ret = crypto_handle_new(&cipher)) != 0) {
            break;
        }
        iv_blob.p = init_vector;
        bits = 0x14;
        iv_blob.n = 0x10;
        info.label = dnas_unmask_attribute_name_mp(dnas_attribute_name_mask_mp_l00, name);
        info.bits = &bits;
        info.salt = dnas_unmask_attribute_name_mp(dnas_attribute_name_mask_mp_l00, salt);
        info.param = &iv_blob;
        info.seed = dnas_unmask_attribute_name_mp(dnas_attribute_name_mask_mp_l00, seed);
        info.flags = 0;
        ret = crypto_handle_generate_and_set(cipher, (void *)crypto_get_cipher_param_methods, &info);
        if (ret == 0) {
            ret = alg_load_encrypt_key_checked_mp_menu(cipher, key_object, &iv, 0);
            if (ret == 0) {
                ret = alg_encrypt_update_checked_mp_menu(cipher, output, &written, blocks * 16, input, blocks * 16, 0, 0);
                if (ret == 0) {
                    ret = alg_encrypt_finish_checked_mp_menu(cipher, output + written, &final_written, blocks * 16 - written, 0, 0);
                }
            }
        }
        break;
    }
    crypto_obj_free(&key_object);
    crypto_handle_free(&cipher);
    return ret;
}
