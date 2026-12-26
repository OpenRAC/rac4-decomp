/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char a[0x101]; char b[0x101]; char _p202[2]; s32 f204; } WebAddressSettings;
extern void *libc_memset(void *, s32, u32);
/* Clears a record of two 257-byte strings and sets its number to -1. */
void web_address_settings_init(WebAddressSettings *record) {
    record->f204 = -1;
    libc_memset(record->a, 0, 0x101);
    libc_memset(record->b, 0, 0x101);
}
