/* cflags: @ee29 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
s32 libc_memset();
void *crypto_malloc(s32);                   /* extern */

/* Allocates an empty attribute list flagged as heap owned. Returns null on failure. */
void *crypto_attrs_new(void) {
    void *attrs;

    attrs = crypto_malloc(0x18);
    if (attrs == NULL) {
        return NULL;
    }
    libc_memset(attrs, 0, 0x18);
    (*(s32 *)((u8 *)(attrs) + 0x14)) = 1;
    return attrs;
}
