/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { void *p; void *q; s32 r; } CipherMode;
typedef struct { s32 value; s32 size; } KeyInfo;
extern CipherMode dnas_des_cbc_decrypt_algorithm;
extern u8 dnas_des_cbc_decrypt_provider_id[];
extern u8 dnas_des_cbc_decrypt_mode_id[];
extern u8 dnas_identifier_mask_mp_menu[];
extern s32 D_00532FF0();
extern u8 *dnas_mix_identifier_mp_menu(u8 *, u8 *);
extern s32 dnas_init_decrypt_menu(s32, void *, s32, s32, s32 *, void *, s32 *);

/* Unscramble the provider and mode names and set up triple decryption with key with an
 * 8 byte initial value in output. Return the setup status. */
s32 dnas_init_des_cbc_decrypt_mp_menu(s32 key, s32 iv, s32 *output) {
    CipherMode algorithm;
    KeyInfo info;
    u8 provider[8];
    u8 mode[8];
    s32 provider_id;
    s32 mode_id;

    algorithm = dnas_des_cbc_decrypt_algorithm;
    __builtin_memcpy(provider, dnas_des_cbc_decrypt_provider_id, 8);
    __builtin_memcpy(mode, dnas_des_cbc_decrypt_mode_id, 8);
    info.value = iv;
    info.size = 8;
    provider_id = (s32)dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, provider);
    mode_id = (s32)dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, mode);
    return dnas_init_decrypt_menu(key, &algorithm, provider_id, mode_id, (s32 *)&info, D_00532FF0, output);
}
