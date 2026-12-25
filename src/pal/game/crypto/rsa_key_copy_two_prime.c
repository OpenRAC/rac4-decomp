/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00515708. */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
    s32 a[4], b[4], c[4];
} RsaTwoPrimeKey;

typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
    s32 prime_count;
    s32 *primes, *exponents, *coefficients;
} RsaKey;

extern s32 rsa_key_copy(void *, RsaKey *);

/* Flattens a two prime RSA private key, with its parts held in fixed arrays, into a multi prime
   key record and copies it with rsa_key_copy. */
void rsa_key_copy_two_prime(void *pool, RsaTwoPrimeKey *key) {
    RsaKey multi;
    s32 *primes = key->a;
    s32 *exponents = key->b;
    s32 *coefficients = key->c;
    multi.f0 = key->f0;
    multi.f4 = key->f4;
    multi.f8 = key->f8;
    multi.fC = key->fC;
    multi.f10 = key->f10;
    multi.f14 = key->f14;
    multi.prime_count = 2;
    multi.primes = primes;
    multi.exponents = exponents;
    multi.coefficients = coefficients;
    rsa_key_copy(pool, &multi);
}
