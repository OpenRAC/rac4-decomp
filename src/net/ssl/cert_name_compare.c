/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_memcmp(const void *, const void *, s32);

/* Compares two 16-byte certificate name digests; returns 0 when they are equal. */
s32 cert_name_compare(s32 *first, s32 *second)
{
    return libc_memcmp(first, second, 16);
}
