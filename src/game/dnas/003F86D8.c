/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"

typedef struct { u8 bytes[8]; } AlgorithmName;
typedef struct { s32 w[3]; } AlgorithmWords;
typedef struct { s32 key; s32 provider; } KeyParams;
typedef struct { void *algorithm; s32 size; } CipherParams;
typedef struct { s32 name; void *value; } Attribute;

extern AlgorithmName D_003CF4B8 __attribute__((section(".data")));
extern AlgorithmName D_003CF4C0 __attribute__((section(".data")));
extern AlgorithmName D_003CF4C8 __attribute__((section(".data")));
extern AlgorithmWords D_003CF4D0 __attribute__((section(".data")));
extern u8 D_003CB8A0[];
extern s32 func_003F81A0(u8 *, void *);
extern s32 func_003FFB10();
extern s32 func_003FCEC0();
extern s32 crypto_obj_new(s32 *);
extern s32 func_003FF7F0(s32, void *, void *);
extern s32 crypto_handle_new(s32 *);
extern s32 crypto_handle_generate_and_set(s32, void *, void *);
extern s32 alg_load_encrypt_key_checked(s32, s32, void *, s32);
extern void crypto_obj_free(s32 *);

/* Initialize a cipher context with key_data under the given algorithm, store it in
 * output and return the status. */
s32 func_003F86D8(s32 key_data, void *algorithm, s32 provider, s32 *output) {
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

    name0 = D_003CF4B8;
    name1 = D_003CF4C0;
    name2 = D_003CF4C8;
    words = D_003CF4D0;
    key_handle = 0;
    context = 0;
    while ((ret = crypto_obj_new(&key_handle)) == 0
           && (key.provider = provider, key.key = key_data, ret = func_003FF7F0(key_handle, func_003FFB10, &key)) == 0
           && (ret = crypto_handle_new(&context)) == 0) {
        cipher.algorithm = algorithm;
        cipher.size = 16;
        length = 20;
        attrs[0].name = func_003F81A0(D_003CB8A0, &name0);
        attrs[0].value = &length;
        attrs[1].name = func_003F81A0(D_003CB8A0, &name1);
        attrs[1].value = &cipher;
        attrs[2].name = func_003F81A0(D_003CB8A0, &name2);
        attrs[2].value = 0;
        ret = crypto_handle_generate_and_set(context, func_003FCEC0, attrs);
        if (ret == 0) {
            ret = alg_load_encrypt_key_checked(context, key_handle, &words, 0);
        }
        break;
    }
    crypto_obj_free(&key_handle);
    *output = context;
    return ret;
}
