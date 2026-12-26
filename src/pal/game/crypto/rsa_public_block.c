/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_005093A8. */
#include "common.h"
#include "names/pal/game.h"

extern void bigint_init(void *);
extern void bigint_free(void *);
extern s32 bigint_from_bytes(u8 *, s32, void *);
extern s32 bigint_bit_length(void *);
extern s32 crypto_error_normalise(s32);
struct RsaPublicKey;

typedef struct {
    u8 data[12];
} BigNumberStorage;

typedef struct RsaPublicKey {
    u32 block_size;
    u8 pad4[8];
    BigNumberStorage modulus;
    BigNumberStorage exponent;
    s32 (*op)(BigNumberStorage *, BigNumberStorage *, BigNumberStorage *, BigNumberStorage *, void *);
} RsaPublicKey;

extern s32 bigint_to_bytes_padded(void *, u32, u32, u32 *, u8 *);

/* Raises one input block to the public exponent modulo the modulus and writes the result, padded
   to the modulus size. Returns 0 or a translated error. */
s32 rsa_public_block(RsaPublicKey *key, u8 *output, u32 *output_length, u32 output_size, u8 *input, void *ctx) {
    BigNumberStorage input_number;
    BigNumberStorage result_number;
    s32 error;

    bigint_init(&result_number);
    bigint_init(&input_number);
    do {
        *output_length = key->block_size;
        if (*output_length > output_size) {
            error = 10;
            break;
        }
        if ((error = bigint_from_bytes(input, key->block_size, &input_number)) != 0) {
            break;
        }
        if ((error = key->op(&input_number, &key->exponent, &key->modulus, &result_number, ctx)) != 0) {
            break;
        }
        error = bigint_to_bytes_padded(&result_number, (bigint_bit_length(&key->modulus) + 7) / 8, output_size, output_length, output);
    } while (0);
    bigint_free(&input_number);
    bigint_free(&result_number);
    if (error == 0) {
        return 0;
    }
    return crypto_error_normalise(error);
}
