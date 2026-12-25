/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 evp_ctx_set_cipher(void);
/* Sets the cipher if one is given and initializes the context for decryption with key and IV.
   Returns 1 on success. */
s32 evp_decrypt_init(u8 *ctx, s32 cipher, s32 key, s32 iv) {
    u8 *method;
    if (cipher != 0 && evp_ctx_set_cipher() == 0) return 0;
    method = *(u8 **)ctx;
    ((void (*)(void *, s32, s32, s32))(*(void **)(method + 0x10)))(ctx, key, iv, 0);
    *(s32 *)(ctx + 4) = 0;
    *(s32 *)(ctx + 8) = 0;
    return 1;
}
