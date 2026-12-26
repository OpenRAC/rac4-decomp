/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { void *p; void *q; s32 r; } CipherMode;
extern CipherMode dnas_des_encrypt_unused_algorithm;
extern u8 dnas_des_encrypt_unused_provider[];
extern u8 dnas_des_encrypt_unused_mode[];
extern u8 dnas_provider_id_mask[];
extern s32 des_parity_key_type_get();
extern u8 *dnas_mix_identifier(u8 *, u8 *);
extern s32 dnas_init_cipher_encrypt_context(s32, void *, s32, s32, s32 *, void *, s32 *);

/* Unscramble the provider and mode names and set up encryption with the 8 byte key in
 * output. Return the setup status. */
s32 dnas_init_des_encrypt_unused(s32 key, s32 *output) {
    CipherMode algorithm;
    u8 provider[8];
    u8 mode[8];
    s32 size;
    s32 provider_id;
    s32 mode_id;

    algorithm = dnas_des_encrypt_unused_algorithm;
    __builtin_memcpy(provider, dnas_des_encrypt_unused_provider, 8);
    __builtin_memcpy(mode, dnas_des_encrypt_unused_mode, 8);
    size = 8;
    provider_id = (s32)dnas_mix_identifier(dnas_provider_id_mask, provider);
    mode_id = (s32)dnas_mix_identifier(dnas_provider_id_mask, mode);
    return dnas_init_cipher_encrypt_context(key, &algorithm, provider_id, mode_id, &size, des_parity_key_type_get, output);
}
