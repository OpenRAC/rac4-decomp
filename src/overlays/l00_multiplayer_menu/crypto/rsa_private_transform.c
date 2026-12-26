/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 is_negative;
    s32 f10;
} BigNumber;

typedef struct {
    BigNumber prime;
    BigNumber f14;
    BigNumber crt_coefficient;
} RsaFactor;

typedef struct {
    u8 pad[0x40];
    s32 factor_count;
    BigNumber *factors;
    u8 pad2[0x4C - 0x48];
    s32 f4C;
    s32 *factor_methods;
} RsaKeyBody;

typedef struct {
    u8 pad[0x10C];
    s32 f10C;
} BigNumberContext;

extern void func_00538180(BigNumber *);
extern int BN_add(BigNumber *r, BigNumber *a, BigNumber *b);
extern int bn_sub(BigNumber *r, BigNumber *a, BigNumber *b);
extern int bn_mod(BigNumber *r, BigNumber *m, BigNumber *d, BigNumberContext *ctx);
extern void bn_clear_free(BigNumber *);
extern BigNumberContext *bn_ctx_new(void);
extern void bn_ctx_free(BigNumberContext *object);
extern BigNumber *bn_copy(BigNumber *a, BigNumber *b);
extern s32 bn_mod_exp_dispatch(s32, BigNumber *, BigNumber *, BigNumber *, s32, BigNumberContext *);
extern int bn_mul(BigNumber *r, BigNumber *a, BigNumber *b, BigNumberContext *ctx);

/* Combines per-factor results into one big number, CRT style. */
s32 rsa_private_transform(BigNumber *arg0, BigNumber *arg1, RsaKeyBody *arg2) {
    BigNumber b;
    BigNumber c;
    BigNumber a;
    BigNumberContext *obj;
    s32 i;
    s32 ret = 1;

    obj = bn_ctx_new();
    if (obj == NULL) {
        ret = 1;
        goto end;
    }
    obj->f10C = arg2->f4C;
    func_00538180(&a);
    func_00538180(&b);
    func_00538180(&c);
    if (bn_mod_exp_dispatch(arg2->factor_methods[0], arg0, arg1, 0, 0, obj) != 0) goto end;
    for (i = 1; i < arg2->factor_count; i++) {
        if (i < 2) {
            bn_copy(&c, &arg2->factors[0]);
        } else {
            bn_mul(&c, &c, &arg2->factors[(i - 1) * 3], obj);
        }
        if (bn_mod_exp_dispatch(arg2->factor_methods[i], &a, arg1, 0, 0, obj) != 0) goto end;
        if (!bn_sub(&a, &a, arg0)) goto end;
        if (a.is_negative) {
            if (!BN_add(&a, &a, &arg2->factors[i * 3])) goto end;
            if (a.is_negative) {
                if (!bn_mod(&a, &a, &arg2->factors[i * 3], obj)) goto end;
                if (!BN_add(&a, &a, &arg2->factors[i * 3])) goto end;
            }
        }
        if (!bn_mul(&b, &a, &arg2->factors[i * 3 + 2], obj)) goto end;
        if (!bn_mod(&a, &b, &arg2->factors[i * 3], obj)) goto end;
        if (!bn_mul(&b, &a, &c, obj)) goto end;
        if (!BN_add(arg0, arg0, &b)) goto end;
    }
    ret = 0;
end:
    if (obj) bn_ctx_free(obj);
    bn_clear_free(&a);
    bn_clear_free(&b);
    bn_clear_free(&c);
    return ret;
}
