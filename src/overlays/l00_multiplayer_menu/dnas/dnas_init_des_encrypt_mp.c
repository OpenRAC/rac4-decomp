/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D0EF8 (src/levels/39_multiplayer_menu/L39_004D0C78.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { void *p; void *q; s32 r; } DnasInitDesEncryptView;

extern u8 *dnas_mix_identifier_mp_menu_2(u8 *mask, u8 *identifier);
extern DnasInitDesEncryptView dnas_des_encrypt_algorithm_mp;
extern u8 dnas_des_encrypt_provider_name_mp[];
extern u8 dnas_des_encrypt_mode_name_mp[];
extern s32 dnas_identifier_mask_mp[];
extern s32 crypto_get_single_key_param_methods();
extern s32 dnas_init_encrypt_mp(s32, void *, s32, s32, s32 *, void *, s32 *);

/* Open a single-key encryption context for key in output. Return the
 * setup status. */
s32 dnas_init_des_encrypt_mp(s32 key, s32 *output) {
    DnasInitDesEncryptView algorithm;
    u8 provider[8];
    u8 mode[8];
    s32 size;
    s32 provider_id;
    s32 mode_id;

    algorithm = dnas_des_encrypt_algorithm_mp;
    __builtin_memcpy(provider, dnas_des_encrypt_provider_name_mp, 8);
    __builtin_memcpy(mode, dnas_des_encrypt_mode_name_mp, 8);
    size = 8;
    provider_id = (s32)dnas_mix_identifier_mp_menu_2((u8 *)dnas_identifier_mask_mp, provider);
    mode_id = (s32)dnas_mix_identifier_mp_menu_2((u8 *)dnas_identifier_mask_mp, mode);
    return dnas_init_encrypt_mp(key, &algorithm, provider_id, mode_id, &size, crypto_get_single_key_param_methods, output);
}
