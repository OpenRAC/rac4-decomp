/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_005091E8. */
#include "common.h"
#include "names/pal/game.h"

extern s32 crypto_error_normalise(s32);

typedef struct {
    u32 blockSize;
    u8 *buf;
    u32 bufLen;
} S_005091E8;

extern void func_00403330(void *, void *, u32);
struct S_005093A8;
extern s32 rsa_public_block(struct S_005093A8 *, u8 *, u32 *, u32, u8 *, void *);

typedef struct {
    u8 data[12];
} N;

typedef struct S_005093A8 {
    u32 len;
    u8 pad4[8];
    N mod;
    N exp;
    s32 (*op)(N *, N *, N *, N *, void *);
} S_005093A8;

/* Feeds input through the RSA public operation one modulus-sized block at a time, buffering a
   partial block, and stores the bytes produced in *output_length. Returns 0 or a translated error. */
s32 rsa_public_update(S_005091E8 *key, u8 *output, u32 *output_length, u32 output_size, u8 *input, u32 input_length, s32 arg6) {
    u32 done;
    u32 bufLen;
    u32 n;
    s32 r;
    u8 *buf;

    *output_length = 0;
    bufLen = key->bufLen;
    n = key->blockSize;
    if (bufLen + input_length < n) {
        func_00403330(key->buf + bufLen, input, input_length);
        key->bufLen += input_length;
        return 0;
    }
    if (bufLen != 0) {
        n -= bufLen;
        func_00403330(key->buf + bufLen, input, n);
        input += n;
        input_length -= n;
        r = rsa_public_block((struct S_005093A8 *)key, output, &done, output_size, key->buf, (void *)arg6);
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
            r = rsa_public_block((struct S_005093A8 *)key, output, &done, output_size, input, (void *)arg6);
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
    func_00403330(buf, input, input_length);
    return 0;
}
