/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D10D8. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct { void *p; void *q; s32 r; } DnasInitTripleEncryptView;
extern DnasInitTripleEncryptView dnas_triple_encrypt_algorithm_mp;
extern u8 dnas_triple_encrypt_provider_name_mp[];
extern u8 dnas_triple_encrypt_mode_name_mp[];
extern s32 dnas_identifier_mask_mp_l00[];
extern s32 crypto_get_triple_key_param_methods(void **);
extern s32 dnas_init_encrypt_mp(s32, void *, s32, s32, s32 *, void *, s32 *);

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

u8 *dnas_mix_identifier_mp_menu_2(u8 *arg0, u8 *arg1);

s32 dnas_init_triple_encrypt_mp(u8 *arg0, u8 *arg1, u8 *arg2, s32 *arg3) {
    DnasInitTripleEncryptView a;
    u8 buf[24];
    u8 b[8];
    u8 c[8];
    s32 n;
    s32 r1;
    s32 r2;
    s32 ret;

    a = dnas_triple_encrypt_algorithm_mp;
    __builtin_memcpy(b, dnas_triple_encrypt_provider_name_mp, 8);
    __builtin_memcpy(c, dnas_triple_encrypt_mode_name_mp, 8);
    copy(buf, arg0, 8);
    copy(buf + 8, arg1, 8);
    copy(buf + 16, arg2, 8);
    n = 8;
    r1 = (s32)dnas_mix_identifier_mp_menu_2((u8 *)dnas_identifier_mask_mp_l00, b);
    r2 = (s32)dnas_mix_identifier_mp_menu_2((u8 *)dnas_identifier_mask_mp_l00, c);
    ret = dnas_init_encrypt_mp((s32)buf, &a, r1, r2, &n, crypto_get_triple_key_param_methods, arg3);
    clear(buf, 24);
    return ret;
}
