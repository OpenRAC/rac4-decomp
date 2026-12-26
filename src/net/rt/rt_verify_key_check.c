/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0x1C]; s32 key; } KeyEntry;

extern s32 dme_key_empty(s32 *arg0);
extern s32 dme_find_key_node(s32 id);
extern s32 rt_public_transform(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 rt_key_bytes_empty(s32 arg0);
extern KeyEntry *rt_find_key_entry(s32 l, s32 key);
extern void rt_sha1(const void *a, s32 b, void *c, s32 d);

/* Hashes the entry key of id arg0 and address arg1 and compares it with the public transform of
   arg3 under modulus arg2. Returns 0 on a match, else -1. */
s32 rt_verify_key_check(s32 id, s32 address, s32 mod, s32 check) {
    u32 expected[16];
    u32 actual[16];
    s32 node;
    KeyEntry *entry;
    u32 i;

    if (check == 0) {
        goto fail;
    }
    if (dme_key_empty((s32 *)mod) != 0) {
        return -1;
    }
    node = dme_find_key_node(id);
    if (node == 0) {
        return -1;
    }
    entry = rt_find_key_entry(node, address);
    if (entry == 0) {
        return -1;
    }
    if (rt_key_bytes_empty(entry->key) != 0) {
        goto fail;
    }
    goto success;
fail:
    return -1;
success:
    rt_sha1((void *)entry->key, 4, expected, 0x40);
    rt_public_transform(mod, check, (s32)actual, 0x40);
    for (i = 0; i < 16; i++) {
        if (expected[i] != actual[i]) {
            goto fail;
        }
    }
    return 0;
}
