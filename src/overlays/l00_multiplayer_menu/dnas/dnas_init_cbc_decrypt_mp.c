/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { void *p; void *q; s32 r; } CipherMode;
typedef struct { s32 value; s32 size; } KeyInfo;
extern CipherMode dnas_cbc_decrypt_algorithm_mp;
extern u8 dnas_cbc_decrypt_provider_name_mp[];
extern u8 dnas_cbc_decrypt_mode_name_mp[];
extern u8 dnas_identifier_mask_mp[];
extern s32 D_00532FF0();
extern u8 *dnas_mix_identifier_mp_menu_2(u8 *, u8 *);
extern s32 dnas_init_decrypt_mp(s32, void *, s32, s32, s32 *, void *, s32 *);

/* Unscramble the provider and mode names and set up triple decryption with key with an
 * 8 byte initial value in output. Return the setup status. */
s32 dnas_init_cbc_decrypt_mp(s32 key, s32 iv, s32 *output) {
    CipherMode algorithm;
    KeyInfo info;
    u8 provider[8];
    u8 mode[8];
    s32 provider_id;
    s32 mode_id;

    algorithm = dnas_cbc_decrypt_algorithm_mp;
    __builtin_memcpy(provider, dnas_cbc_decrypt_provider_name_mp, 8);
    __builtin_memcpy(mode, dnas_cbc_decrypt_mode_name_mp, 8);
    info.value = iv;
    info.size = 8;
    provider_id = (s32)dnas_mix_identifier_mp_menu_2(dnas_identifier_mask_mp, provider);
    mode_id = (s32)dnas_mix_identifier_mp_menu_2(dnas_identifier_mask_mp, mode);
    return dnas_init_decrypt_mp(key, &algorithm, provider_id, mode_id, (s32 *)&info, D_00532FF0, output);
}
