/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { void *p; void *q; s32 w; } Iv;
typedef struct { s32 a; s32 b; } Pair;
typedef struct { s32 p; s32 n; } Param;
typedef struct { u8 *label; s32 *bits; u8 *salt; Param *param; u8 *seed; s32 flags; } Info;

extern u8 D_003CF468[];
extern u8 D_003CF470[];
extern u8 D_003CF478[];
extern Iv D_003CF480;
extern u8 D_003CB8A0[];
extern u8 *func_003F81A0(u8 *, u8 *);
extern s32 crypto_obj_new(s32 *);
extern void func_003FFB10(void);
extern s32 func_003FF7F0(s32, void *, Pair *);
extern s32 crypto_handle_new(s32 *);
extern void func_003FCEC0(void);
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

    __builtin_memcpy(name, D_003CF468, 8);
    __builtin_memcpy(salt, D_003CF470, 8);
    __builtin_memcpy(seed, D_003CF478, 8);
    iv = D_003CF480;
    key_object = 0;
    context = 0;
    while ((result = crypto_obj_new(&key_object)) == 0) {
        key.b = key_size;
        key.a = key_data;
        if ((result = func_003FF7F0(key_object, (void *)func_003FFB10, &key)) != 0) {
            break;
        }
        if ((result = crypto_handle_new(&context)) != 0) {
            break;
        }
        param.p = iv_data;
        bits = 0x14;
        param.n = 0x10;
        info.label = func_003F81A0(D_003CB8A0, name);
        info.bits = &bits;
        info.salt = func_003F81A0(D_003CB8A0, salt);
        info.param = &param;
        info.seed = func_003F81A0(D_003CB8A0, seed);
        info.flags = 0;
        result = crypto_handle_generate_and_set(context, (void *)func_003FCEC0, &info);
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
