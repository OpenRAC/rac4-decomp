/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void *crypto_malloc(s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

// Allocates 0x34 bytes; when that fails, calls `ERR_put_error` with 0xB, 0xEA and 0x21 and returns the pointer.
void *X509_STORE_CTX_new(void) {
    void *p = crypto_malloc(0x34);

    if (p == 0) {
        ERR_put_error(0xB, 0xEA, 0x21, 0, 0);
    }
    return p;
}
