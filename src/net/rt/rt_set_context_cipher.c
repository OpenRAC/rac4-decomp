/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 dme_find_key_node(s32);
extern s32 dme_heap_alloc(s32 *out, s64 id);
extern void rt_stream_cipher_init(s32, s32);
extern s32 rt_key_bytes_empty(s32 arg0);

/* Stores value `value` and the 64-byte key `key` on the node of id arg0 and initializes its two
   cipher states from the key. Returns 0, or -1 for an unknown id or empty key. */
s32 rt_set_context_cipher(s32 id, s32 value, s32 key) {
    u8 *node;

    node = (u8 *)dme_find_key_node(id);
    if (node == NULL) {
        return -1;
    }
    if (rt_key_bytes_empty(key) != 0) {
        return -1;
    }
    if (*(s32 *)(node + 0x2C) == 0) {
        dme_heap_alloc((s32 *)(node + 0x2C), 0x40);
    }
    if (*(s32 *)(node + 0x24) == 0) {
        dme_heap_alloc((s32 *)(node + 0x24), 0x10C);
    }
    if (*(s32 *)(node + 0x28) == 0) {
        dme_heap_alloc((s32 *)(node + 0x28), 0x10C);
    }
    *(s32 *)(node + 0x18) = value;
    libc_memcpy((u8 *)*(s32 *)(node + 0x2C), (u8 *)key, 0x40);
    rt_stream_cipher_init(*(s32 *)(node + 0x24), key);
    rt_stream_cipher_init(*(s32 *)(node + 0x28), key);
    return 0;
}
