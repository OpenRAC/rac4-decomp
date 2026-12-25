/* cflags: @ee29 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
s32 libc_memset();
void *crypto_malloc(s32);                   /* extern */

/* Allocates a zeroed 0x18 byte attribute record with its owned flag set. Returns null on
   failure. */
void *func_L00_00541590(void) {
    void *attr;

    attr = crypto_malloc(0x18);
    if (attr == NULL) {
        return NULL;
    }
    libc_memset(attr, 0, 0x18);
    (*(s32 *)((u8 *)(attr) + 0x14)) = 1;
    return attr;
}
