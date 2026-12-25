/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char _p0[0x14]; u8 *f14; u8 *f18; u8 *f1C; } Ent_20;
extern s32 dme_find_key_node(s32);
extern Ent_20 *rt_find_key_entry(s32, s32);
extern void *libc_memset(void *, s32, s32);
/* Clears the control key and first cipher state of the entry for ids a and address. The second state
   is cleared only when its pointer is NULL. */
void rt_reset_entry_cipher(s32 id, s32 address) {
    s32 node;
    Ent_20 *entry;
    node = dme_find_key_node(id);
    if (node == 0) {
        return;
    }
    entry = rt_find_key_entry(node, address);
    if (entry == 0) {
        return;
    }
    if (entry->f1C != 0) {
        libc_memset(entry->f1C, 0, 0x40);
    }
    if (entry->f14 != 0) {
        libc_memset(entry->f14, 0, 0x10C);
    }
    if (entry->f18 == 0) {
        libc_memset(entry->f18, 0, 0x10C);
    }
}
