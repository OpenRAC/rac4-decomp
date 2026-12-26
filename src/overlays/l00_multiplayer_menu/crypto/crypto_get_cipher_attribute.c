/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 low;
    s32 high;
} EffectiveBits;
typedef struct {
    s32 _p0;
    s32 block_size;
    s32 key_len;
    s32 iv_len;
} CipherMethod;
typedef struct {
    CipherMethod *method;
    char _p4[0x80 - 0x4];
    s32 key_override;
    char _p84[0x4];
    EffectiveBits effective_bits;
} CipherContext;
typedef struct {
    char _p0[0x1C];
    CipherContext *ctx;
} CipherOperation;

/* Write the selected key, IV or block size or effective bit count
 * to out. Return zero or an unknown attribute error. */
s32 crypto_get_cipher_attribute(CipherOperation *operation, s32 which, void *out) {
    s32 status = 0;

    if (which == 1) {
        *(s32 *)out = operation->ctx->method->key_len;
    } else if (which == 5) {
        *(s32 *)out = operation->ctx->key_override;
    } else if (which == 6) {
        *(s32 *)out = operation->ctx->method->iv_len;
    } else if (which == 10) {
        *(s32 *)out = operation->ctx->method->block_size;
    } else if (which == 8) {
        *(EffectiveBits *)out = operation->ctx->effective_bits;
    } else {
        status = 0x2722;
    }
    return status;
}
