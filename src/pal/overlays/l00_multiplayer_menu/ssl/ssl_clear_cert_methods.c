/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 ssl_cert_methods[];
extern void *libc_memset(void *destination, s32 value, u32 count);

/* Zeroes the 0xE8-byte table of certificate method callbacks. */
void ssl_clear_cert_methods(void)
{
    libc_memset(ssl_cert_methods, 0, 0xE8);
}
