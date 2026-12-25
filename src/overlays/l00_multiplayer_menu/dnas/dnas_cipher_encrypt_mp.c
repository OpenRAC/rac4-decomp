/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct { void *p; void *q; s32 w; } Iv;
typedef struct { s32 a; s32 b; } Pair;
typedef struct { s32 p; s32 n; } Param;
typedef struct { u8 *label; s32 *bits; u8 *salt; Param *param; u8 *seed; s32 flags; } Info;

extern u8 D_L00_004B0CB8[];
extern u8 D_L00_004B0CC0[];
extern u8 D_L00_004B0CC8[];
extern Iv D_L00_004B0CD0;
extern u8 D_L00_004A99D0[];
extern u8 *func_L00_0055B880(u8 *, u8 *);
extern s32 crypto_obj_new(s32 *);
extern void func_L00_005330C0(void);
extern s32 func_003FF7F0(s32, void *, Pair *);
extern s32 crypto_handle_new(s32 *);
extern void func_L00_005306A0(void);
extern s32 crypto_handle_generate_and_set(s32, void *, Info *);
extern s32 func_L00_00532880(s32, s32, void *, s32);
extern s32 func_L00_00532910(s32, s32, s32 *, s32, s32, s32, s32, s32);
extern s32 func_L00_005329F0(s32, s32, s32 *, s32, s32, s32);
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

    __builtin_memcpy(name, D_L00_004B0CB8, 8);
    __builtin_memcpy(salt, D_L00_004B0CC0, 8);
    __builtin_memcpy(seed, D_L00_004B0CC8, 8);
    iv = D_L00_004B0CD0;
    key_object = 0;
    cipher = 0;
    while ((ret = crypto_obj_new(&key_object)) == 0) {
        key_blob.b = key_size;
        key_blob.a = cipher_key;
        if ((ret = func_003FF7F0(key_object, (void *)func_L00_005330C0, &key_blob)) != 0) {
            break;
        }
        if ((ret = crypto_handle_new(&cipher)) != 0) {
            break;
        }
        iv_blob.p = init_vector;
        bits = 0x14;
        iv_blob.n = 0x10;
        info.label = func_L00_0055B880(D_L00_004A99D0, name);
        info.bits = &bits;
        info.salt = func_L00_0055B880(D_L00_004A99D0, salt);
        info.param = &iv_blob;
        info.seed = func_L00_0055B880(D_L00_004A99D0, seed);
        info.flags = 0;
        ret = crypto_handle_generate_and_set(cipher, (void *)func_L00_005306A0, &info);
        if (ret == 0) {
            ret = func_L00_00532880(cipher, key_object, &iv, 0);
            if (ret == 0) {
                ret = func_L00_00532910(cipher, output, &written, blocks * 16, input, blocks * 16, 0, 0);
                if (ret == 0) {
                    ret = func_L00_005329F0(cipher, output + written, &final_written, blocks * 16 - written, 0, 0);
                }
            }
        }
        break;
    }
    crypto_obj_free(&key_object);
    crypto_handle_free(&cipher);
    return ret;
}
