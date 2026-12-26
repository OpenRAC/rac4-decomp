/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u32 words[16];
} Block64;
typedef struct {
    u8 pad0[0x18];
    s32 state;
    s32 key;
} KeyEntry;
typedef struct {
    u8 pad0[0x18];
    s32 first;
    s32 second;
    s32 third;
    u8 pad24[4];
    s32 state;
    s32 key;
} KeyNode;
extern void rt_seeded_rc4_init(s32 arg0, s32 arg1, s32 arg2);
extern void rt_stream_cipher_decrypt(s32, u8 *, u32);
extern u32 rt_transform_blocks(s32, s32, u8 *, u8 *, u32);
extern s32 rt_key_bytes_empty(s32 arg0);
extern void rt_sha1(u8 *, u32, u32 *, s32);
extern void rt_add_block(u8 *, s32);
extern void rt_get_shared_key_blocks(Block64 *, Block64 *);

/* Decrypt size bytes of a packet in place with the key that its header names, and check the
 * digest in the header. Return 0, -1 without a node or a key, or -2 on a wrong digest. */
s32 rt_decode_entry_packet(KeyNode *node, KeyEntry *entry, u32 header, u8 *data, u32 size) {
    Block64 first;
    Block64 second;
    Block64 key;
    Block64 unused;
    u32 hash;
    u32 cipher;
    s32 status = 0;

    hash = 0;
    if (!node) {
        return -1;
    }
    switch (header & 0xE0000000) {
    case 0xE0000000:
        rt_transform_blocks(node->second, node->third, data, data, size);
        break;
    case 0x80000000:
        rt_get_shared_key_blocks(&first, &second);
        rt_transform_blocks((s32)&first, (s32)&second, data, data, size);
        break;
    case 0x60000000:
        if (!entry || rt_key_bytes_empty(entry->key)) {
            status = -1;
            break;
        }
        rt_seeded_rc4_init(entry->state, entry->key, header);
        rt_stream_cipher_decrypt(entry->state, data, size);
        break;
    case 0x20000000:
        if (rt_key_bytes_empty(node->key)) {
            status = -1;
            break;
        }
        rt_seeded_rc4_init(node->state, node->key, header);
        rt_stream_cipher_decrypt(node->state, data, size);
        break;
    case 0x40000000:
        status = -1;
        break;
    case 0:
        break;
    default:
        status = -1;
        break;
    }
    if (size && !status) {
        rt_sha1(data, size, &hash, 4);
        hash = (hash & 0x1FFFFFFF) | (header & 0xE0000000);
        if (header != hash) {
            cipher = header & 0xE0000000;
            if (cipher == 0xE0000000) {
                /* Never taken: only 0xE0000000 gets here. It still sets the size of the stack. */
                if (cipher == 0x80000000) {
                    rt_get_shared_key_blocks(&key, &unused);
                    rt_add_block(data, (s32)&key);
                } else {
                    rt_add_block(data, node->second);
                }
                rt_sha1(data, size, &hash, 4);
                hash = (hash & 0x1FFFFFFF) | (header & 0xE0000000);
            }
        }
        if (header != hash) {
            status = -2;
        }
    }
    return status;
}
