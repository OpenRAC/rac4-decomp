/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { u8 b[8]; } K8;
typedef struct { u8 *p; s32 z0; s32 q; s32 *n; u8 *r; s32 z1; } Args;
extern u8 dnas_identifier_mask_mp[];
extern K8 dnas_context_decrypt_label_name_mp;
u8 *dnas_mix_identifier_mp_menu_2(u8 *, u8 *);
s32 func_005306A0(s32 *);
s32 crypto_handle_new(s32 *);
s32 crypto_handle_generate_and_set(s32, s32 (*)(s32 *), Args *);
s32 alg_load_decrypt_key_checked_mp_menu(s32, s32, void *, s32);
s32 crypto_obj_new(s32 *);
void crypto_obj_free(s32 *);
s32 crypto_obj_apply_getter(s32, s32, s32);

/* Sets up a decryption context from the key object and the two XORed tables, stores it in the
   last argument and returns 0 or an error code. */
s32 dnas_init_decrypt_mp(s32 a0, void *a1, u8 *a2, s32 a3, s32 *t0, s32 t1, s32 *t2) {
    K8 k = dnas_context_decrypt_label_name_mp;
    s32 h = 0;
    s32 s = 0;
    s32 r;
    Args A;
    while ((r = crypto_obj_new(&h)) == 0
           && (r = crypto_obj_apply_getter(h, t1, a0)) == 0
           && (r = crypto_handle_new(&s)) == 0) {
        A.p = a2;
        A.q = a3;
        A.n = t0;
        A.z0 = 0;
        A.r = dnas_mix_identifier_mp_menu_2(dnas_identifier_mask_mp, k.b);
        A.z1 = 0;
        r = crypto_handle_generate_and_set(s, func_005306A0, &A);
        if (r == 0) {
            r = alg_load_decrypt_key_checked_mp_menu(s, h, a1, 0);
        }
        break;
    }
    crypto_obj_free(&h);
    *t2 = s;
    return r;
}
