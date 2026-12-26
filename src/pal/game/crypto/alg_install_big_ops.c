#include "common.h"
#include "names/pal/game.h"

typedef struct { s32 cap; s32 n; u64 *d; } BigNumber;

typedef struct {
    void *mod_exp;
    void *mod_exp_pair;
    void *mod_exp_crt;
    void *check_inverse_exists;
    void *mod;
    void *gcd;
    void *mul_mod;
} BigNumberOps;

extern s32 bigint_mod_exp(BigNumber *, BigNumber *, BigNumber *, BigNumber *, s32);
extern s32 bigint_mod_exp_pair();
extern s32 bigint_mod_exp_crt();
extern s32 bigint_check_inverse_exists();
extern s32 bigint_mod();
extern s32 bigint_gcd();
extern s32 bigint_mul_mod();

/* Fills a table of seven big number operations, using the built-in one for each argument that is
   null. */
void alg_install_big_ops(BigNumberOps *ops, void *mod_exp, void *b, void *mod_exp_crt, void *d, void *mod, void *f, void *g)
{
    if (mod_exp != 0) {
        ops->mod_exp = mod_exp;
    } else {
        ops->mod_exp = bigint_mod_exp;
    }
    if (b != 0) {
        ops->mod_exp_pair = b;
    } else {
        ops->mod_exp_pair = bigint_mod_exp_pair;
    }
    if (mod_exp_crt != 0) {
        ops->mod_exp_crt = mod_exp_crt;
    } else {
        ops->mod_exp_crt = bigint_mod_exp_crt;
    }
    if (d != 0) {
        ops->check_inverse_exists = d;
    } else {
        ops->check_inverse_exists = bigint_check_inverse_exists;
    }
    if (mod != 0) {
        ops->mod = mod;
    } else {
        ops->mod = bigint_mod;
    }
    if (f != 0) {
        ops->gcd = f;
    } else {
        ops->gcd = bigint_gcd;
    }
    if (g != 0) {
        ops->mul_mod = g;
    } else {
        ops->mul_mod = bigint_mul_mod;
    }
}
