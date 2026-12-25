/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00515A70. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct { s32 f0, f4, f8, fC, f10, f14, prime_count; s32 *primes; s32 *exponents; s32 *coefficients; } RsaKey;
extern u8 rsa_private_key_id[];
extern s32 alg_fetch_or_make_entry(s32, RsaKey **, u8 *);
extern s32 crypto_pool_alloc(s32, s32 **, s32);

/* Fetches the private key stored in a pool and, if it has two primes, copies its 16 words into a
   newly allocated flat record. Returns 0x20F for another prime count. */
s32 rsa_key_fetch_two_prime(s32 **out, s32 pool) {
    RsaKey *key;
    s32 error;
    s32 *words;

    error = alg_fetch_or_make_entry(pool, &key, rsa_private_key_id);
    if (error != 0) {
        return error;
    }
    if (key->prime_count != 2) {
        return 0x20F;
    }
    error = crypto_pool_alloc(pool, out, 0x40);
    if (error != 0) {
        return error;
    }
    words = *out;
    words[0] = key->f0;
    words[1] = key->f4;
    words[2] = key->f8;
    words[3] = key->fC;
    words[4] = key->f10;
    words[5] = key->f14;
    words[6] = key->primes[0];
    words[7] = key->primes[1];
    words[8] = key->primes[2];
    words[9] = key->primes[3];
    words[10] = key->exponents[0];
    words[11] = key->exponents[1];
    words[12] = key->exponents[2];
    words[13] = key->exponents[3];
    words[14] = key->coefficients[0];
    words[15] = key->coefficients[1];
    return error;
}
