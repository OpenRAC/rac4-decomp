/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void evp_cipher_ctx_free(void *);

/* Free the object's handle if set. */
s32 crypto_release_cipher(void *arg0) {
    void *h = *(void **)((u8 *)arg0 + 0x1C);
    if (h != 0) {
        evp_cipher_ctx_free(h);
        *(s32 *)((u8 *)arg0 + 0x1C) = 0;
    }
    return 0;
}
