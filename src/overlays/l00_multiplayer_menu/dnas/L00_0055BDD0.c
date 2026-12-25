/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"

typedef struct { u8 bytes[8]; } AlgorithmName;
typedef struct { s32 w[3]; } AlgorithmWords;
typedef struct { s32 key; s32 provider; } KeyParams;
typedef struct { void *algorithm; s32 size; } CipherParams;
typedef struct { s32 name; void *value; } Attribute;

extern AlgorithmName D_004B0D08 __attribute__((section(".data")));
extern AlgorithmName D_004B0D10 __attribute__((section(".data")));
extern AlgorithmName D_004B0D18 __attribute__((section(".data")));
extern AlgorithmWords D_004B0D20 __attribute__((section(".data")));
extern u8 D_004A99D0[];
extern s32 func_L00_0055B880(u8 *, void *);
extern s32 func_L00_005330C0();
extern s32 func_L00_005306A0();
extern s32 crypto_obj_new(s32 *);
extern s32 func_003FF7F0(s32, void *, void *);
extern s32 crypto_handle_new(s32 *);
extern s32 crypto_handle_generate_and_set(s32, void *, void *);
extern s32 func_L00_00532880(s32, s32, void *, s32);
extern void crypto_obj_free(s32 *);

/* Initialize a cipher context with key_data under the given algorithm, store it in
 * output and return the status. */
s32 func_L00_0055BDD0(s32 key_data, void *algorithm, s32 provider, s32 *output) {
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

    name0 = D_004B0D08;
    name1 = D_004B0D10;
    name2 = D_004B0D18;
    words = D_004B0D20;
    key_handle = 0;
    context = 0;
    while ((ret = crypto_obj_new(&key_handle)) == 0
           && (key.provider = provider, key.key = key_data, ret = func_003FF7F0(key_handle, func_L00_005330C0, &key)) == 0
           && (ret = crypto_handle_new(&context)) == 0) {
        cipher.algorithm = algorithm;
        cipher.size = 16;
        length = 20;
        attrs[0].name = func_L00_0055B880(D_004A99D0, &name0);
        attrs[0].value = &length;
        attrs[1].name = func_L00_0055B880(D_004A99D0, &name1);
        attrs[1].value = &cipher;
        attrs[2].name = func_L00_0055B880(D_004A99D0, &name2);
        attrs[2].value = 0;
        ret = crypto_handle_generate_and_set(context, func_L00_005306A0, attrs);
        if (ret == 0) {
            ret = func_L00_00532880(context, key_handle, &words, 0);
        }
        break;
    }
    crypto_obj_free(&key_handle);
    *output = context;
    return ret;
}
