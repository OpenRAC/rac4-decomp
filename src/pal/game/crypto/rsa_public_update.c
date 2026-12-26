/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_005091E8. */
#include "common.h"
#include "names/pal/game.h"

extern s32 crypto_error_normalise(s32);

typedef struct {
    u32 blockSize;
    u8 *buf;
    u32 bufLen;
} RsaBlockBuffer;

extern void mem_copy_checked(void *, void *, u32);
struct RsaPublicKey;
extern s32 rsa_public_block(struct RsaPublicKey *, u8 *, u32 *, u32, u8 *, void *);

typedef struct {
    u8 data[12];
} BigInt;

typedef struct RsaPublicKey {
    u32 len;
    u8 pad4[8];
    BigInt mod;
    BigInt exp;
    s32 (*op)(BigInt *, BigInt *, BigInt *, BigInt *, void *);
} RsaPublicKey;

/* Feeds input through the RSA public operation one modulus-sized block at a time, buffering a
   partial block, and stores the bytes produced in *output_length. Returns 0 or a translated error. */
s32 rsa_public_update(RsaBlockBuffer *key, u8 *output, u32 *output_length, u32 output_size, u8 *input, u32 input_length, s32 arg6) {
    u32 done;
    u32 bufLen;
    u32 n;
    s32 r;
    u8 *buf;

    *output_length = 0;
    bufLen = key->bufLen;
    n = key->blockSize;
    if (bufLen + input_length < n) {
        mem_copy_checked(key->buf + bufLen, input, input_length);
        key->bufLen += input_length;
        return 0;
    }
    if (bufLen != 0) {
        n -= bufLen;
        mem_copy_checked(key->buf + bufLen, input, n);
        input += n;
        input_length -= n;
        r = rsa_public_block((struct RsaPublicKey *)key, output, &done, output_size, key->buf, (void *)arg6);
        if (r != 0) {
            return crypto_error_normalise(r);
        }
        output_size -= done;
        output += done;
        *output_length += done;
        n = key->blockSize;
    }
    if (input_length >= n) {
        do {
            r = rsa_public_block((struct RsaPublicKey *)key, output, &done, output_size, input, (void *)arg6);
            if (r != 0) {
                return crypto_error_normalise(r);
            }
            output_size -= done;
            input_length -= key->blockSize;
            input += key->blockSize;
            output += done;
            *output_length += done;
        } while (input_length >= key->blockSize);
    }
    buf = key->buf;
    key->bufLen = input_length;
    mem_copy_checked(buf, input, input_length);
    return 0;
}
