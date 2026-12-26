/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D10D8. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct { void *p; void *q; s32 r; } DnasInitTripleEncryptView;
extern DnasInitTripleEncryptView dnas_triple_des_encrypt_algorithm;
extern u8 dnas_triple_des_encrypt_provider[];
extern u8 dnas_triple_des_encrypt_mode[];
extern s32 dnas_provider_id_mask[];
extern s32 des3_key_type_get(void **);
extern s32 dnas_init_cipher_encrypt_context(s32, void *, s32, s32, s32 *, void *, s32 *);

static __inline__ void copy(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

static __inline__ void clear(u8 *p, s32 n) {
    u8 *q = p + n - 1;
    s32 i;

    for (i = 0; i < n; i++) {
        *q-- = 0;
    }
}

u8 *dnas_mix_identifier(u8 *arg0, u8 *arg1);

s32 dnas_init_triple_des_encrypt(u8 *arg0, u8 *arg1, u8 *arg2, s32 *arg3) {
    DnasInitTripleEncryptView a;
    u8 buf[24];
    u8 b[8];
    u8 c[8];
    s32 n;
    s32 r1;
    s32 r2;
    s32 ret;

    a = dnas_triple_des_encrypt_algorithm;
    __builtin_memcpy(b, dnas_triple_des_encrypt_provider, 8);
    __builtin_memcpy(c, dnas_triple_des_encrypt_mode, 8);
    copy(buf, arg0, 8);
    copy(buf + 8, arg1, 8);
    copy(buf + 16, arg2, 8);
    n = 8;
    r1 = (s32)dnas_mix_identifier((u8 *)dnas_provider_id_mask, b);
    r2 = (s32)dnas_mix_identifier((u8 *)dnas_provider_id_mask, c);
    ret = dnas_init_cipher_encrypt_context((s32)buf, &a, r1, r2, &n, des3_key_type_get, arg3);
    clear(buf, 24);
    return ret;
}
