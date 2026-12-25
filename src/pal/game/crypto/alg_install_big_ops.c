#include "common.h"
#include "names/pal/game.h"

typedef struct { s32 cap; s32 n; u64 *d; } S;

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fC;
    void *f10;
    void *f14;
    void *f18;
} Type1;

extern s32 bigint_mod_exp(S *, S *, S *, S *, s32);
extern s32 bigint_mod_exp_pair();
extern s32 bigint_mod_exp_crt();
extern s32 bigint_check_inverse_exists();
extern s32 bigint_mod();
extern s32 bigint_gcd();
extern s32 bigint_mul_mod();

/* Fills a table of seven big number operations, using the built-in one for each argument that is
   null. */
void alg_install_big_ops(Type1 *ops, void *mod_exp, void *b, void *mod_exp_crt, void *d, void *mod, void *f, void *g)
{
    if (mod_exp != 0) {
        ops->f0 = mod_exp;
    } else {
        ops->f0 = bigint_mod_exp;
    }
    if (b != 0) {
        ops->f4 = b;
    } else {
        ops->f4 = bigint_mod_exp_pair;
    }
    if (mod_exp_crt != 0) {
        ops->f8 = mod_exp_crt;
    } else {
        ops->f8 = bigint_mod_exp_crt;
    }
    if (d != 0) {
        ops->fC = d;
    } else {
        ops->fC = bigint_check_inverse_exists;
    }
    if (mod != 0) {
        ops->f10 = mod;
    } else {
        ops->f10 = bigint_mod;
    }
    if (f != 0) {
        ops->f14 = f;
    } else {
        ops->f14 = bigint_gcd;
    }
    if (g != 0) {
        ops->f18 = g;
    } else {
        ops->f18 = bigint_mul_mod;
    }
}
