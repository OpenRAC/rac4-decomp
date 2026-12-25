/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern u32 libc_strlen(const char *);
extern char *xml_pool_alloc(void *, u32);
extern void *libc_memcpy(void *, const void *, u32);
/* Copies a string (measured when length is 0) into the pool with a zero byte; returns null for a null
   string or no memory. */
char *xml_pool_strdup(void *pool, const char *text, u32 length) {
    char *copy;
    if (text == 0) {
        return 0;
    }
    if (length == 0) {
        length = libc_strlen(text);
    }
    copy = xml_pool_alloc(pool, length + 1);
    if (copy == 0) {
        return 0;
    }
    libc_memcpy(copy, text, length);
    copy[length] = 0;
    return copy;
}
