/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 dme_find_key_node(s32);
extern void libc_memcpy(u8 *, u8 *, s32);
extern void libc_memset(void *, s32, s32);
extern s32 dme_key_empty(s32 *arg0);
extern s32 dme_heap_alloc(s32 *out, s64 id);
extern void *rt_alloc_key_entry();
extern void rt_append_key_entry(void *arg0, void *arg1);
extern void *rt_find_key_entry(s32, s32);

/* Copies the 64-byte key `key` into the entry for id arg0 and address arg1, creating it if
   needed; an empty key clears it. Returns 0, or -1 when the id is unknown. */
s32 rt_set_entry_key(s32 id, s32 address, s32 key) {
    s32 *entry;
    s32 node;

    node = dme_find_key_node(id);
    if (node == 0) {
        return -1;
    }
    entry = rt_find_key_entry(node, address);
    if (dme_key_empty((s32 *)key) != 0) {
        if (entry != NULL && entry[4] != 0) {
            libc_memset((void *)entry[4], 0, 0x40);
        }
        return 0;
    }
    if (entry == NULL) {
        entry = rt_alloc_key_entry();
        entry[2] = address;
        rt_append_key_entry((void *)node, entry);
    }
    if (entry[4] == 0) {
        dme_heap_alloc(entry + 4, 0x40);
    }
    libc_memcpy((u8 *)entry[4], (u8 *)key, 0x40);
    return 0;
}
