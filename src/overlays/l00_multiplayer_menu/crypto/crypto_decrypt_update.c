/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x1C];
    void *ctx;
} CipherBio;
extern s32 evp_cipher_update(void *, s32, s32, s32, s32);

/* Passes input and output on to the cipher of bio. Returns 0. */
s32 crypto_decrypt_update(CipherBio *bio, s32 key, s32 iv, s32 type, s32 encrypt) {
    evp_cipher_update(bio->ctx, type, encrypt, key, iv);
    return 0;
}
