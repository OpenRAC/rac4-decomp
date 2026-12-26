/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void hmac_ctx_free(u8 *object);

/* Frees the object's sub-record at 0x1C, clearing it, and returns 0. */
s32 crypto_release_digest(void *arg0) {
    u8 *obj = (u8 *)arg0;
    s32 *p = *(s32 **)(obj + 0x1C);

    if (p != 0) {
        if (*p != 0) {
            *p = 0;
        }
        hmac_ctx_free(*(u8 **)(obj + 0x1C));
        *(s32 *)(obj + 0x1C) = 0;
    }
    return 0;
}
