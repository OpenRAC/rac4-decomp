#include "common.h"
#include "names/levels.h"

extern void evp_encrypt_init(void);
extern void evp_decrypt_init(void);

/* Starts an encryption or decryption depending on the direction flag; a negative flag reuses the
   direction stored in the context. */
void evp_cipher_init(s32 *ctx, s32 arg1, s32 arg2, s32 arg3, s32 encrypt) {
    if (encrypt < 0) {
        encrypt = ctx[1];
    }
    if (encrypt != 0) {
        evp_encrypt_init();
    } else {
        evp_decrypt_init();
    }
}
