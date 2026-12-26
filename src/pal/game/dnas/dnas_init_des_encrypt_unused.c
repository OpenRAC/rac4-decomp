/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D0EF8. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct { void *p; void *q; s32 r; } CipherMode;
extern CipherMode dnas_des_encrypt_unused_algorithm;
extern u8 dnas_des_encrypt_unused_provider[];
extern u8 dnas_des_encrypt_unused_mode[];
extern s32 dnas_provider_id_mask[];
extern s32 D_003FFA40[];
extern s32 dnas_init_cipher_encrypt_context(s32, void *, s32, s32, s32 *, void *, s32 *);

u8 *dnas_mix_identifier(u8 *arg0, u8 *arg1);

s32 dnas_init_des_encrypt_unused(s32 arg0, s32 *arg1) {
    CipherMode a;
    u8 b[8];
    u8 c[8];
    s32 n;
    s32 r1;
    s32 r2;

    a = dnas_des_encrypt_unused_algorithm;
    __builtin_memcpy(b, dnas_des_encrypt_unused_provider, 8);
    __builtin_memcpy(c, dnas_des_encrypt_unused_mode, 8);
    n = 8;
    r1 = (s32)dnas_mix_identifier((u8 *)dnas_provider_id_mask, b);
    r2 = (s32)dnas_mix_identifier((u8 *)dnas_provider_id_mask, c);
    return dnas_init_cipher_encrypt_context(arg0, &a, r1, r2, &n, D_003FFA40, arg1);
}
