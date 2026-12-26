/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { char s[8]; } Label8_55C098;
typedef struct { char s[12]; } __attribute__((aligned(4))) Label12_55C098;
typedef struct { void *data; s32 length; } DataBlob;
typedef struct {
    u8 *name1;
    s32 *tagLength;
    u8 *name2;
    DataBlob *iv;
    u8 *name3;
    s32 end;
} CipherParams;

extern Label8_55C098 dnas_rc6_decrypt_rounds_name_mp;
extern Label8_55C098 dnas_rc6_decrypt_block_param_name_mp;
extern Label8_55C098 dnas_rc6_decrypt_third_name_mp;
extern Label12_55C098 dnas_rc6_decrypt_key_algorithm_mp;
extern u8 dnas_attribute_name_mask_mp_l00[];
extern s32 D_L00_005306A0[];
extern s32 D_L00_005330C0[];
extern u8 *dnas_unmask_attribute_name_mp(u8 *mask, u8 *identifier);
extern s32 crypto_obj_new(s32 *);
extern s32 crypto_obj_init_with_type(s32, void *, void *);
extern s32 crypto_handle_new(s32 *);
extern s32 crypto_handle_generate_and_set(s32, void *, CipherParams *);
extern s32 alg_load_decrypt_key_checked_mp_menu(s32, s32, void *, s32);
extern void crypto_obj_free(s32 *);

/* Builds a decryption context for the key with a 20-byte tag and a 16-byte vector; returns the
   library status and stores the context. */
s32 dnas_init_rc6_decrypt_mp(void *data, void *vector, s32 length, s32 *output) {
    Label8_55C098 first = dnas_rc6_decrypt_rounds_name_mp;
    Label8_55C098 second = dnas_rc6_decrypt_block_param_name_mp;
    Label8_55C098 third = dnas_rc6_decrypt_third_name_mp;
    Label12_55C098 algorithm = dnas_rc6_decrypt_key_algorithm_mp;
    DataBlob key;
    DataBlob iv;
    CipherParams params;
    s32 tagLength;
    s32 key_handle = 0;
    s32 context = 0;
    s32 ret;

    while ((ret = crypto_obj_new(&key_handle)) == 0 && (key.length = length, key.data = data, ret = crypto_obj_init_with_type(key_handle, D_L00_005330C0, &key)) == 0
           && (ret = crypto_handle_new(&context)) == 0) {
        iv.data = vector;
        iv.length = 0x10;
        tagLength = 0x14;
        params.name1 = dnas_unmask_attribute_name_mp(dnas_attribute_name_mask_mp_l00, (u8 *)&first);
        params.tagLength = &tagLength;
        params.name2 = dnas_unmask_attribute_name_mp(dnas_attribute_name_mask_mp_l00, (u8 *)&second);
        params.iv = &iv;
        params.name3 = dnas_unmask_attribute_name_mp(dnas_attribute_name_mask_mp_l00, (u8 *)&third);
        params.end = 0;
        ret = crypto_handle_generate_and_set(context, D_L00_005306A0, &params);
        if (ret == 0) {
            ret = alg_load_decrypt_key_checked_mp_menu(context, key_handle, &algorithm, 0);
        }
        break;
    }
    crypto_obj_free(&key_handle);
    *output = context;
    return ret;
}
