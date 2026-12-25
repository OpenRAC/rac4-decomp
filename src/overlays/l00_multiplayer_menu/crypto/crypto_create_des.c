/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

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
} CipherContext;

typedef struct {
    u8 pad0[0x1C];
    CipherContext *ctx;
} CipherOperation;

extern s32 crypto_create_cipher(CipherOperation *);

/* Creates the cipher context with an 8-byte key and IV and returns the setup status. */
s32 crypto_create_des(CipherOperation *operation) {
    s32 status = crypto_create_cipher(operation);
    if (status == 0) {
        operation->ctx->method->key_len = 8;
        operation->ctx->key_override = 8;
        operation->ctx->method->iv_len = 8;
    }
    return status;
}
