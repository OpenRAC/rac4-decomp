/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct { u8 b[8]; } K8;
typedef struct { u8 *p; s32 z0; s32 q; s32 *n; u8 *r; s32 z1; } Args;
extern u8 dnas_provider_id_mask[];
extern K8 dnas_encrypt_context_label;
u8 *dnas_mix_identifier(u8 *, u8 *);
s32 dnas_get_cipher_method(s32 *);
s32 crypto_handle_new(s32 *);
s32 crypto_handle_generate_and_set(s32, s32 (*)(s32 *), Args *);
s32 alg_load_encrypt_key_checked(s32, s32, void *, s32);
s32 crypto_obj_new(s32 *);
void crypto_obj_free(s32 *);
s32 crypto_obj_init_with_type(s32, s32, s32);

s32 dnas_init_cipher_encrypt_context(s32 a0, void *a1, u8 *a2, s32 a3, s32 *t0, s32 t1, s32 *t2) {
    K8 k = dnas_encrypt_context_label;
    s32 h = 0;
    s32 s = 0;
    s32 r;
    Args A;
    while ((r = crypto_obj_new(&h)) == 0
           && (r = crypto_obj_init_with_type(h, t1, a0)) == 0
           && (r = crypto_handle_new(&s)) == 0) {
        A.p = a2;
        A.q = a3;
        A.n = t0;
        A.z0 = 0;
        A.r = dnas_mix_identifier(dnas_provider_id_mask, k.b);
        A.z1 = 0;
        r = crypto_handle_generate_and_set(s, dnas_get_cipher_method, &A);
        if (r == 0) {
            r = alg_load_encrypt_key_checked(s, h, a1, 0);
        }
        break;
    }
    crypto_obj_free(&h);
    *t2 = s;
    return r;
}
