#include "common.h"
#include "names/levels.h"

extern s32 evp_encrypt_init(s32 *, s32, s32, s32);
extern s32 evp_decrypt_init(s32 *, s32, s32, s32);

/* Starts an encryption or decryption depending on the direction flag; a negative flag reuses the
   direction stored in the context. */
s32 evp_cipher_init(s32 *ctx, s32 arg1, s32 arg2, s32 arg3, s32 encrypt) {
    s32 result;

    if (encrypt < 0) {
        encrypt = ctx[1];
    }
    if (encrypt != 0) {
        result = evp_encrypt_init(ctx, arg1, arg2, arg3);
    } else {
        result = evp_decrypt_init(ctx, arg1, arg2, arg3);
    }
    return result;
}
