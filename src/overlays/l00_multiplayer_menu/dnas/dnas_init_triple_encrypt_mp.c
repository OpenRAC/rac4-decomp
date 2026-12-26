/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D10D8 (src/levels/39_multiplayer_menu/L39_004D0C78.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { void *p; void *q; s32 r; } DnasInitTripleEncryptView;

extern u8 *dnas_mix_identifier_mp_menu_2(u8 *mask, u8 *identifier);
extern DnasInitTripleEncryptView dnas_triple_encrypt_algorithm_mp;
extern u8 dnas_triple_encrypt_provider_name_mp[];
extern u8 dnas_triple_encrypt_mode_name_mp[];
extern s32 dnas_identifier_mask_mp[];
extern s32 crypto_get_triple_key_param_methods(void **);
extern s32 dnas_init_encrypt_mp(s32, void *, s32, s32, s32 *, void *, s32 *);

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

/* Assemble three key parts and initialize encryption in output. Clear
 * the temporary keys and return the setup status. */
s32 dnas_init_triple_encrypt_mp(u8 *first, u8 *second, u8 *third, s32 *output) {
    DnasInitTripleEncryptView algorithm;
    u8 keys[24];
    u8 provider[8];
    u8 mode[8];
    s32 size;
    s32 provider_id;
    s32 mode_id;
    s32 ret;

    algorithm = dnas_triple_encrypt_algorithm_mp;
    __builtin_memcpy(provider, dnas_triple_encrypt_provider_name_mp, 8);
    __builtin_memcpy(mode, dnas_triple_encrypt_mode_name_mp, 8);
    copy(keys, first, 8);
    copy(keys + 8, second, 8);
    copy(keys + 16, third, 8);
    size = 8;
    provider_id = (s32)dnas_mix_identifier_mp_menu_2((u8 *)dnas_identifier_mask_mp, provider);
    mode_id = (s32)dnas_mix_identifier_mp_menu_2((u8 *)dnas_identifier_mask_mp, mode);
    ret = dnas_init_encrypt_mp((s32)keys, &algorithm, provider_id, mode_id, &size, crypto_get_triple_key_param_methods, output);
    clear(keys, 24);
    return ret;
}
