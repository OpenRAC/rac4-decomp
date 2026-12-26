/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_005090B8. */
#include "common.h"
#include "names/pal/game.h"

typedef struct BigNumberStorage {
    s32 w[3];
} BigNumberStorage;

typedef struct RsaPublicKey {
    s32 block_size;
    void *block_buffer;
    s32 f8;
    BigNumberStorage modulus;
    BigNumberStorage exponent;
} RsaPublicKey;

typedef struct In {
    u8 *n;
    s32 nlen;
    u8 *e;
    s32 elen;
} In;

extern void bigint_init(void *);
extern void bigint_free(void *);
extern s32 bigint_from_bytes(u8 *, s32, void *);
extern s32 bigint_set_word(s32, void *);
extern s32 bigint_compare(void *, void *);
extern s32 bigint_bit_length(void *);
extern void *lib_malloc(s32);
extern s32 crypto_error_normalise(s32);

/* Loads the RSA modulus and public exponent as big numbers, rejects an exponent not above 1 and
   allocates a block buffer of the modulus size. Returns 0 or a translated error. */
s32 rsa_public_init(RsaPublicKey *key, In *source) {
    BigNumberStorage one;
    s32 result;

    bigint_init(&key->modulus);
    bigint_init(&key->exponent);
    bigint_init(&one);
    key->block_buffer = 0;
    do {
        if ((result = bigint_from_bytes(source->n, source->nlen, &key->modulus)) != 0)
            break;
        if ((result = bigint_from_bytes(source->e, source->elen, &key->exponent)) != 0)
            break;
        if ((result = bigint_set_word(1, &one)) != 0)
            break;
        if (!bigint_compare(&key->exponent, &one)) {
            result = 0x11;
            break;
        }
        key->block_size = (bigint_bit_length(&key->modulus) + 7) / 8;
        if ((key->block_buffer = lib_malloc(key->block_size)) == 0) {
            result = 0x10;
            break;
        }
        key->f8 = 0;
    } while (0);
    bigint_free(&one);
    if (result == 0) {
        return 0;
    }
    return crypto_error_normalise(result);
}
