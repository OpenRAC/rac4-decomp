/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void libc_memset(void *, s32, s32);
extern s32 dme_key_empty(s32 *arg0);
extern s32 dme_find_key_node(s32);
extern s32 dme_heap_alloc(s32 *out, s64 id);

/* Installs the two 64-byte key blocks at blocks on the node of id arg0, or clears them when either
   is empty. Returns 0, or -1 when the id is unknown. */
s32 rt_set_context_blocks(s32 id, s32 blocks) {
    s32 node;
    s32 first;
    s32 second;

    node = dme_find_key_node(id);
    if (node == 0) {
        return -1;
    }
    if (dme_key_empty((s32 *)blocks) != 0 || dme_key_empty((s32 *)(blocks + 0x40)) != 0) {
        first = *(s32 *)(node + 0x1C);
        if (first != 0) {
            libc_memset((void *)first, 0, 0x40);
        }
        second = *(s32 *)(node + 0x20);
        if (second != 0) {
            libc_memset((void *)second, 0, 0x40);
        }
        return 0;
    }
    if (*(s32 *)(node + 0x1C) == 0) {
        dme_heap_alloc((s32 *)(node + 0x1C), 0x40);
    }
    if (*(s32 *)(node + 0x20) == 0) {
        dme_heap_alloc((s32 *)(node + 0x20), 0x40);
    }
    libc_memcpy(*(u8 **)(node + 0x1C), (u8 *)blocks, 0x40);
    libc_memcpy(*(u8 **)(node + 0x20), (u8 *)(blocks + 0x40), 0x40);
    return 0;
}
