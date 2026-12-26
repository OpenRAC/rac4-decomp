/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char _p0[0x10]; u8 *key; } KeyEntry;
extern s32 dme_find_key_node(s32);
extern KeyEntry *rt_find_key_entry(s32, s32);
extern s32 dme_key_empty(u8 *);
extern void *libc_memcpy(void *, void *, s32);
extern void *libc_memset(void *, s32, s32);
/* Copies the 64-byte key of id a and address `address` to dst. Returns 0, or clears dst and returns -1
   when there is none. */
s32 rt_get_entry_key(s32 id, s32 address, u8 *dst) {
    s32 node;
    KeyEntry *entry;
    node = dme_find_key_node(id);
    if (node != 0) {
        entry = rt_find_key_entry(node, address);
        if (entry != 0 && dme_key_empty(entry->key) == 0) {
            libc_memcpy(dst, entry->key, 0x40);
            return 0;
        }
    }
    if (dst != 0) {
        libc_memset(dst, 0, 0x40);
    }
    return -1;
}
