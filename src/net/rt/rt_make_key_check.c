/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct KeyEntry { u8 pad[0x1C]; s32 key; } KeyEntry;
extern s32 dme_key_empty(s32 *arg0);
extern s32 dme_find_key_node(s32 id);
extern u32 rt_transform_blocks(s32 a, s32 b, u8 *src, u8 *dst, u32 len);
extern s32 rt_key_bytes_empty(s32 arg0);
extern KeyEntry *rt_find_key_entry(s32 l, u32 key);
extern void rt_sha1(s32 a, s32 b, void *c, s32 d);

/* Builds the 64-byte key check for id a and address b: hashes the entry key to 64 bytes and
   transforms it with modulus c and exponent d. Returns 0, or -1 when something is missing. */
s32 rt_make_key_check(s32 id, s32 address, s32 *mod, s32 *exp, u8 *out) {
    s32 node;
    KeyEntry *entry;
    if (out != 0) {
        if (dme_key_empty(mod) != 0) {
            return -1;
        }
        if (dme_key_empty(exp) == 0) {
            node = dme_find_key_node(id);
            if (node == 0) {
                return -1;
            }
            entry = rt_find_key_entry(node, address);
            if (entry == 0) {
                return -1;
            }
            if (rt_key_bytes_empty(entry->key) == 0) {
                goto ok;
            }
        }
    }
    return -1;
ok:
    rt_sha1(entry->key, 4, out, 0x40);
    rt_transform_blocks((s32)mod, (s32)exp, out, out, 0x40);
    return 0;
}
