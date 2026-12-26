/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u64 *p;
    s32 n;
    s32 pad[6];
} Buf;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 prime;
    s32 subprime;
    s32 generator;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 flags;
    s32 montgomery;
} DsaKey;

extern void func_00538180(Buf *);
extern s32 func_00538D50(void);
extern void ERR_put_error(int, int, int, int, int);
extern s32 crypto_random_get_method(void);
extern void bn_sub(Buf *, Buf *, s32);
extern s32 bn_mod(void *, void *, s32, void *);
extern void *bn_mod_inverse(void *, Buf *, s32, void *);
extern s32 bn_num_bits(s32);
extern void bn_clear_free(void *);
extern void *bn_new(void);
extern void *bn_ctx_new(void);
extern void bn_ctx_free(void *);
extern s32 bn_cmp(Buf *, s32);
extern s32 bn_mod_exp_mont_recipe(void *, s32, Buf *, s32, void *, s32);
extern s32 bn_mont_ctx_set(s32, s32, void *);
extern s32 bnrand(Buf *, s32, s32, s32, s32);

/* Picks a random nonce and computes its modular inverse and the signature's inverse_nonce value, replacing
   the two output big numbers. Returns 1 on success. */
s32 dsa_sign_setup(DsaKey *dsa, void *bn_ctx, void **r_out, void **inverse_out) {
    Buf nonce;
    s32 ok = 0;
    void *ctx;
    void *inverse_nonce = 0;
    void *r_value = 0;
    s32 t;
    s32 seed;

    if (bn_ctx == 0) {
        ctx = bn_ctx_new();
        if (ctx == 0) goto err;
    } else {
        ctx = bn_ctx;
    }
    if (dsa->montgomery == 0 && (dsa->flags & 1)) {
        t = func_00538D50();
        dsa->montgomery = t;
        if (t != 0) {
            if (!bn_mont_ctx_set(t, dsa->prime, ctx)) goto err;
        }
    }
    inverse_nonce = 0;
    func_00538180(&nonce);
    r_value = bn_new();
    if (r_value == 0) goto err;
    for (;;) {
        seed = crypto_random_get_method();
        if (!bnrand(&nonce, seed, bn_num_bits(dsa->subprime), 1, 0)) goto err;
        if (bn_cmp(&nonce, dsa->subprime) >= 0) {
            bn_sub(&nonce, &nonce, dsa->subprime);
        }
        if (nonce.n != 0 && (nonce.n != 1 || *nonce.p != 0)) break;
    }
    if (!bn_mod_exp_mont_recipe(r_value, dsa->generator, &nonce, dsa->prime, ctx, dsa->montgomery)) goto err;
    if (!bn_mod(r_value, r_value, dsa->subprime, ctx)) goto err;
    inverse_nonce = bn_mod_inverse(0, &nonce, dsa->subprime, ctx);
    if (inverse_nonce == 0) goto err;
    if (*inverse_out != 0) bn_clear_free(*inverse_out);
    if (*r_out != 0) bn_clear_free(*r_out);
    *inverse_out = r_value;
    ok = 1;
    r_value = 0;
    *r_out = inverse_nonce;
    inverse_nonce = 0;
    goto done;
err:
    ERR_put_error(0xA, 0x6A, 0x803, 0, 0);
done:
    if (bn_ctx == 0) bn_ctx_free(ctx);
    if (inverse_nonce != 0) bn_clear_free(inverse_nonce);
    if (r_value != 0) bn_clear_free(r_value);
    bn_clear_free(&nonce);
    return ok;
}
