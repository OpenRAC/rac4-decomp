/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 low;
    s32 high;
} EffectiveBits;
typedef struct {
    s32 nid;
    s32 block_size;
    s32 key_len;
    s32 iv_len;
} CipherMethod;
typedef struct {
    CipherMethod *method;
    u8 pad4[0x7C];
    s32 key_override;
    u8 pad84[4];
    EffectiveBits effective_bits;
} CipherContext;
typedef struct {
    u8 pad0[0x1C];
    CipherContext *ctx;
} CipherOperation;

/* Set the key length, block size, IV length, effective bit count or key override of the
 * operation's cipher from the value at in. Return zero or an unknown attribute error. */
s32 crypto_set_cipher_attribute(CipherOperation *operation, s32 which, void *in) {
    s32 status = 0;

    if (which == 1) {
        operation->ctx->method->key_len = *(s32 *)in;
    } else if (which == 5) {
        operation->ctx->key_override = *(s32 *)in;
    } else if (which == 6) {
        operation->ctx->method->iv_len = *(s32 *)in;
    } else if (which == 10) {
        operation->ctx->method->block_size = *(s32 *)in;
    } else if (which == 8) {
        operation->ctx->effective_bits = *(EffectiveBits *)in;
    } else {
        status = 0x2722;
    }
    return status;
}
