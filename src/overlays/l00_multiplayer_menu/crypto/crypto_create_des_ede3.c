/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

extern s32 crypto_create_cipher(void *);
typedef struct {
    s32 pad0[2];
    s32 key_len;
    s32 iv_len;
} CipherMethod;
typedef struct {
    CipherMethod *method;
    s32 pad4[31];
    s32 key_override;
} CipherContext;

/* Allocate cipher state for operation, set a 24-byte key and an 8-byte
 * IV and return setup status. */
s32 crypto_create_des_ede3(void *operation) {
    s32 status = crypto_create_cipher(operation);
    if (status == 0) {
        (*(CipherContext **)((char *)operation + 0x1C))->method->key_len = 0x18;
        (*(CipherContext **)((char *)operation + 0x1C))->key_override = 0x18;
        (*(CipherContext **)((char *)operation + 0x1C))->method->iv_len = 8;
    }
    return status;
}
