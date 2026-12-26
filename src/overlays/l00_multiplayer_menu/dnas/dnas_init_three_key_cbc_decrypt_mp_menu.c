/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 *dnas_mix_identifier_mp_menu(u8 *, u8 *);
extern u8 dnas_identifier_mask_mp_menu[];
extern s32 dnas_init_decrypt_menu(s32, void *, s32, s32, s32 *, void *, s32 *);
typedef struct { void *p; void *q; s32 r; } DnasInitTripleEncryptView;
extern DnasInitTripleEncryptView dnas_triple_cbc_decrypt_algorithm;
extern u8 dnas_triple_cbc_decrypt_provider_id[];
extern u8 dnas_triple_cbc_decrypt_mode_id[];
extern s32 crypto_get_triple_key_param_methods(s32 *);

/* Copy n bytes from the source to the destination. */
static __inline__ void copy(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* Clear n bytes of the temporary buffer. */
static __inline__ void clear(u8 *p, s32 n) {
    u8 *q = p + n - 1;
    s32 i;

    for (i = 0; i < n; i++) {
        *q-- = 0;
    }
}

/* Assemble three key parts and initialize decryption in output. Clear the temporary keys and
   return the setup status. */
s32 dnas_init_three_key_cbc_decrypt_mp_menu(u8 *first, u8 *second, u8 *third, s32 *output) {
    DnasInitTripleEncryptView algorithm;
    u8 keys[24];
    u8 provider[8];
    u8 mode[8];
    s32 size;
    s32 provider_id;
    s32 mode_id;
    s32 ret;

    algorithm = dnas_triple_cbc_decrypt_algorithm;
    __builtin_memcpy(provider, dnas_triple_cbc_decrypt_provider_id, 8);
    __builtin_memcpy(mode, dnas_triple_cbc_decrypt_mode_id, 8);
    copy(keys, first, 8);
    copy(keys + 8, second, 8);
    copy(keys + 16, third, 8);
    size = 8;
    provider_id = (s32)dnas_mix_identifier_mp_menu((u8 *)dnas_identifier_mask_mp_menu, provider);
    mode_id = (s32)dnas_mix_identifier_mp_menu((u8 *)dnas_identifier_mask_mp_menu, mode);
    ret = dnas_init_decrypt_menu((s32)keys, &algorithm, provider_id, mode_id, &size, crypto_get_triple_key_param_methods, output);
    clear(keys, 24);
    return ret;
}
