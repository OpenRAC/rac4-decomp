/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 *dnas_mix_identifier(u8 *mask, u8 *identifier);
extern s32 dnas_provider_id_mask[];
extern s32 dnas_init_decrypt(s32 key_data, void *algorithm, s32 provider, s32 mode, s32 *params, void *key_type, s32 *output);
extern s32 dnas_init_decrypt(s32, void *, s32, s32, s32 *, void *, s32 *);
extern s32 des3_key_type_get(void **);
typedef struct { void *p; void *q; s32 r; } DnasInitTripleCbcEncryptView_003F6F00;
typedef struct { s32 iv; s32 length; } DnasInitTripleCbcEncryptView2_003F6F00;
extern DnasInitTripleCbcEncryptView_003F6F00 dnas_three_key_cbc_decrypt_algorithm;
extern u8 dnas_three_key_cbc_decrypt_provider[];
extern u8 dnas_three_key_cbc_decrypt_mode[];
/* Copy n bytes from the source to the destination. */
static __inline__ void copy_003F6F00(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}
/* Clear n bytes of the temporary buffer. */
static __inline__ void clear_003F6F00(u8 *p, s32 n) {
    u8 *q = p + n - 1;
    s32 i;

    for (i = 0; i < n; i++) {
        *q-- = 0;
    }
}

/* Set up the three-key encryption context with iv in output. Clear
 * the temporary keys and return the status. */
s32 dnas_init_three_key_cbc_decrypt(u8 *first, u8 *second, u8 *third, s32 iv, s32 *output) {
    DnasInitTripleCbcEncryptView_003F6F00 algorithm;
    u8 keys[24];
    DnasInitTripleCbcEncryptView2_003F6F00 params;
    u8 provider[8];
    u8 mode[8];
    s32 provider_id;
    s32 mode_id;
    s32 ret;

    algorithm = dnas_three_key_cbc_decrypt_algorithm;
    __builtin_memcpy(provider, dnas_three_key_cbc_decrypt_provider, 8);
    __builtin_memcpy(mode, dnas_three_key_cbc_decrypt_mode, 8);
    copy_003F6F00(keys, first, 8);
    copy_003F6F00(keys + 8, second, 8);
    copy_003F6F00(keys + 16, third, 8);
    params.iv = iv;
    params.length = 8;
    provider_id = (s32)dnas_mix_identifier((u8 *)dnas_provider_id_mask, provider);
    mode_id = (s32)dnas_mix_identifier((u8 *)dnas_provider_id_mask, mode);
    ret = dnas_init_decrypt((s32)keys, &algorithm, provider_id, mode_id, (s32 *)&params, des3_key_type_get, output);
    clear_003F6F00(keys, 24);
    return ret;
}
