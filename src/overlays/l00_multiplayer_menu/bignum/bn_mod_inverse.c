/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    unsigned long *d;
    int top;
    int dmax;
    int neg;
    int flags;
} Bignum;

typedef struct {
    int depth;
    Bignum temps[12];
} BignumContext;

extern Bignum *bn_new(void);
extern void bn_free(Bignum *a);
extern int func_L00_00538508(Bignum *a, unsigned long w);
extern Bignum *bn_copy(Bignum *a, Bignum *b);
extern int BN_div(Bignum *dv, Bignum *rm, Bignum *m, Bignum *d, BignumContext *ctx);
extern int func_L00_00538DE0(Bignum *r, Bignum *a, Bignum *b, BignumContext *ctx);
extern int BN_add(Bignum *r, Bignum *a, Bignum *b);
extern int bn_sub(Bignum *r, Bignum *a, Bignum *b);
extern int bn_mod(Bignum *r, Bignum *m, Bignum *d, BignumContext *ctx);

/* Finds the inverse of a modulo modulus with the extended Euclidean algorithm, writing it to in or to
   a new bignum. Returns null if there is no inverse or on failure. */
Bignum *bn_mod_inverse(Bignum *out_inverse, Bignum *a, Bignum *modulus, BignumContext *ctx) {
    Bignum *A, *B, *X, *Y, *M, *D, *result, *T;
    Bignum *return_value = 0;
    int sign;

    A = &ctx->temps[ctx->depth];
    B = &ctx->temps[ctx->depth + 1];
    X = &ctx->temps[ctx->depth + 2];
    D = &ctx->temps[ctx->depth + 3];
    M = &ctx->temps[ctx->depth + 4];
    Y = &ctx->temps[ctx->depth + 5];
    ctx->depth += 6;
    if (out_inverse == 0)
        result = bn_new();
    else
        result = out_inverse;
    if (result == 0) goto err;

    func_L00_00538508(X, 0);
    func_L00_00538508(Y, 1);
    if (bn_copy(A, a) == 0) goto err;
    if (bn_copy(B, modulus) == 0) goto err;
    sign = 1;

    while (!((B->top == 0) || ((B->top == 1) && (B->d[0] == 0)))) {
        if (!BN_div(D, M, A, B, ctx)) goto err;
        T = A;
        A = B;
        B = M;
        if (!func_L00_00538DE0(T, D, X, ctx)) goto err;
        if (!BN_add(T, T, Y)) goto err;
        M = Y;
        Y = X;
        X = T;
        sign = -sign;
    }
    if (sign < 0) {
        if (!bn_sub(Y, modulus, Y)) goto err;
    }

    if ((A->top == 1) && (A->d[0] == 1)) {
        if (!bn_mod(result, Y, modulus, ctx)) goto err;
    } else {
        goto err;
    }
    return_value = result;
err:
    if ((return_value == 0) && (out_inverse == 0)) bn_free(result);
    ctx->depth -= 6;
    return return_value;
}
