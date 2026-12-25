/* cflags: @ee29 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
s32 libc_memset();
s32 ERR_put_error(s32, s32, s32, s32, s32); /* extern */
void *crypto_malloc(s32);                   /* extern */

/* Allocates a cleared certificate container (0x70 bytes) with a reference count of 1, selecting
   its first key slot. Returns it, or null after reporting an allocation error. */
void *ssl_cert_new(void) {
    void *cert;

    cert = crypto_malloc(0x70);
    if (cert == NULL) {
        ERR_put_error(0x14, 0xA3, 0x21, 0, 0);
        return NULL;
    }
    libc_memset(cert, 0, 0x70);
    (*(void **)((u8 *)(cert) + 4)) = (void *) (cert + 0x40);
    (*(s32 *)((u8 *)(cert) + 0x6C)) = 1;
    return cert;
}
