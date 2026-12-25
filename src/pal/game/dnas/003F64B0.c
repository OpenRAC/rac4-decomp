/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct { u8 b[8]; } K8;
typedef struct { u8 *p; s32 z0; s32 q; s32 *n; u8 *r; s32 z1; } Args;
extern u8 D_003CA128[];
extern K8 D_003CF358;
u8 *func_003F6470(u8 *, u8 *);
s32 func_003FCEC0__pal(s32 *);
s32 crypto_handle_new(s32 *);
s32 crypto_handle_generate_and_set(s32, s32 (*)(s32 *), Args *);
s32 alg_load_encrypt_key_checked(s32, s32, void *, s32);
s32 crypto_obj_new(s32 *);
void crypto_obj_free(s32 *);
s32 func_003FF7F0__pal(s32, s32, s32);

s32 func_003F64B0__pal(s32 a0, void *a1, u8 *a2, s32 a3, s32 *t0, s32 t1, s32 *t2) {
    K8 k = D_003CF358;
    s32 h = 0;
    s32 s = 0;
    s32 r;
    Args A;
    while ((r = crypto_obj_new(&h)) == 0
           && (r = func_003FF7F0__pal(h, t1, a0)) == 0
           && (r = crypto_handle_new(&s)) == 0) {
        A.p = a2;
        A.q = a3;
        A.n = t0;
        A.z0 = 0;
        A.r = func_003F6470(D_003CA128, k.b);
        A.z1 = 0;
        r = crypto_handle_generate_and_set(s, func_003FCEC0__pal, &A);
        if (r == 0) {
            r = alg_load_encrypt_key_checked(s, h, a1, 0);
        }
        break;
    }
    crypto_obj_free(&h);
    *t2 = s;
    return r;
}
