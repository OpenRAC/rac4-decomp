/* cflags: @ee29 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
s32 libc_memset();
s32 crypto_free(void *);                  /* extern */

/* Wipes and frees a growable buffer's data and then the buffer itself. */
void buf_mem_free(void *buffer) {
    void *data;

    if (buffer != NULL) {
        data = (*(void **)((u8 *)(buffer) + 4));
        if (data != NULL) {
            libc_memset(data, 0, (*(s32 *)((u8 *)(buffer) + 8)));
            crypto_free((*(void **)((u8 *)(buffer) + 4)));
        }
        crypto_free(buffer);
    }
}
