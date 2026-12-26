/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D0FE8. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct { void *p; void *q; s32 r; } DnasInitDesCbcEncryptView;
typedef struct { s32 v; s32 n; } S8;
extern DnasInitDesCbcEncryptView dnas_des_cbc_encrypt_algorithm_mp;
extern u8 dnas_des_cbc_encrypt_provider_name_mp[];
extern u8 dnas_des_cbc_encrypt_mode_name_mp[];
extern s32 dnas_identifier_mask_mp_l00[];
extern s32 D_L00_005334F0[];
extern s32 dnas_init_encrypt_mp(s32, void *, s32, s32, s32 *, void *, s32 *);

u8 *dnas_mix_identifier_mp_menu_2(u8 *arg0, u8 *arg1);

s32 dnas_init_des_cbc_encrypt_mp(s32 arg0, s32 arg1, s32 *arg2) {
    DnasInitDesCbcEncryptView a;
    S8 v;
    u8 b[8];
    u8 c[8];
    s32 r1;
    s32 r2;

    a = dnas_des_cbc_encrypt_algorithm_mp;
    __builtin_memcpy(b, dnas_des_cbc_encrypt_provider_name_mp, 8);
    __builtin_memcpy(c, dnas_des_cbc_encrypt_mode_name_mp, 8);
    v.v = arg1;
    v.n = 8;
    r1 = (s32)dnas_mix_identifier_mp_menu_2((u8 *)dnas_identifier_mask_mp_l00, b);
    r2 = (s32)dnas_mix_identifier_mp_menu_2((u8 *)dnas_identifier_mask_mp_l00, c);
    return dnas_init_encrypt_mp(arg0, &a, r1, r2, (s32 *)&v, D_L00_005334F0, arg2);
}
