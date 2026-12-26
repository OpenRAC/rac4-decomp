/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { u8 name; char _p1[0x7F]; u8 address[8]; s32 age; } DnsCacheEntry;
extern void *libc_memset(void *, s32, u32);
/* Clears the 8 entries of the table and marks each as unused with -1. */
void dns_cache_clear(DnsCacheEntry *e) {
    s32 i;
    for (i = 7; i != -1; i--) {
        e->name = 0;
        libc_memset(e->address, 0, 8);
        e->age = -1;
        e++;
    }
}
