/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 dme_find_key_node();
s32 rt_free_key_entry(s32);
s32 rt_find_key_entry(s32, s32);
s32 rt_unlink_key_entry(s32, s32);

/* Unlinks and frees the key entry for address `address` under id `id`, if present. */
void rt_remove_key_entry(s32 id, s32 address) {
    s32 node;
    s32 entry;

    node = dme_find_key_node();
    entry = rt_find_key_entry(node, address);
    if (entry != 0) {
        rt_unlink_key_entry(node, entry);
        rt_free_key_entry(entry);
    }
}
