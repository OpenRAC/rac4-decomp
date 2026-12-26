/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0015DC28, func_0015DC68, func_0015E3D0, func_0015E448, func_0015E550, func_0015E718 and func_0015EFC0.
 * The callers only match when the key test and the entry allocator are compiled in the same file. */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct DmeEntry {
    struct DmeEntry *prev;
    struct DmeEntry *next;
    u32 address;
    s32 padC;
    u32 *data;
    void *primary;
    void *secondary;
    u8 *control;
} DmeEntry;

typedef struct DmeNode {
    struct DmeNode *prev;
    struct DmeNode *next;
    DmeEntry *head;
    DmeEntry *tail;
    s32 id;
    s32 value;
    s32 state;
    void *first;
    void *second;
    void *primary;
    void *secondary;
    void *config;
} DmeNode;

typedef struct {
    u32 words[16];
} DmeBlock64;

extern DmeNode *dme_find_key_node(s32);
extern DmeEntry *rt_find_key_entry(DmeNode *, u32);
extern void rt_append_key_entry(DmeNode *, DmeEntry *);
extern s32 rt_set_entry_key(s32, u32, const void *);
extern void rt_stream_cipher_init(void *, const void *);
extern s32 dme_key_empty(const u32 *);
extern s32 dme_heap_alloc(void *, s64);
extern void rt_sha1(const void *, u32, void *, u32);
extern void rt_get_shared_key_blocks(DmeBlock64 *, DmeBlock64 *);
extern void rt_seeded_rc4_init(void *, const u8 *, u32);
extern void rt_stream_cipher_encrypt(void *, u8 *, u32);
extern void rt_public_transform(const void *, const void *, void *, u32);
extern void *libc_memcpy(void *, const void *, u32);
extern void *libc_memset(void *, s32, u32);

/* Returns 1 when there is no key or its 64 bytes are all zero. */
s32 rt_key_bytes_empty(const u8 *key) {
    u32 i;

    if (key) {
        for (i = 0; i < 64; i++) {
            if (key[i]) {
                return 0;
            }
        }
    }
    return 1;
}

/* Allocates a key entry with its links and storage pointers cleared. Returns it, or NULL. */
DmeEntry *rt_alloc_key_entry(void) {
    DmeEntry *block;
    DmeEntry *entry;

    dme_heap_alloc(&block, sizeof(DmeEntry));
    entry = block;
    if (entry != 0) {
        entry->prev = 0;
        entry->padC = 1;
        entry->next = 0;
        entry->data = 0;
        entry->primary = 0;
        entry->secondary = 0;
        entry->control = 0;
        entry->address = 0;
    }
    return entry;
}

/* Copies the configured key of id first to out. Returns 0, or clears out and returns -1 when
   unavailable. The second argument is unused. */
s32 rt_get_context_cipher(s32 id, s32 second, u8 *out) {
    DmeNode *node = dme_find_key_node(id);

    if (out != 0) {
        if (node != 0 && rt_key_bytes_empty(node->config) == 0) {
            libc_memcpy(out, node->config, 0x40);
            return 0;
        }
        libc_memset(out, 0, 0x40);
    }
    return -1;
}

/* Finds or creates the entry for address under id, stores the key and seeds both cipher states
   from it. Returns 0, or -1 for an unknown id or empty key. */
s32 rt_set_entry_cipher(s32 id, u32 address, const void *key) {
    DmeNode *node;
    DmeEntry *entry;

    node = dme_find_key_node(id);
    if (node == 0) {
        return -1;
    }
    if (rt_key_bytes_empty(key) != 0) {
        return -1;
    }
    entry = rt_find_key_entry(node, address);
    if (entry == 0) {
        entry = rt_alloc_key_entry();
        entry->address = address;
        rt_append_key_entry(node, entry);
    }
    if (entry->control == 0) {
        dme_heap_alloc(&entry->control, 0x40);
    }
    if (entry->primary == 0) {
        dme_heap_alloc(&entry->primary, 0x10C);
    }
    if (entry->secondary == 0) {
        dme_heap_alloc(&entry->secondary, 0x10C);
    }
    libc_memcpy(entry->control, key, 0x40);
    rt_stream_cipher_init(entry->primary, key);
    rt_stream_cipher_init(entry->secondary, key);
    return 0;
}

/* Copies the entry key for id and address key to out. Returns 0, or -1 (clearing out) when there
   is none. */
s32 rt_get_entry_cipher(s32 id, u32 address, u8 *out) {
    DmeNode *node = dme_find_key_node(id);
    DmeEntry *entry;

    if (node == 0) {
        return -1;
    }
    if (out == 0) {
        return -1;
    }
    entry = rt_find_key_entry(node, address);
    if (entry == 0 || rt_key_bytes_empty(entry->control) != 0) {
        libc_memset(out, 0, 0x40);
        return -1;
    }
    libc_memcpy(out, entry->control, 0x40);
    return 0;
}

/* Copies the data key, control key and cipher states of one entry to another, creating the
   destination. Returns 0, or -1 when a node or the source entry is missing. */
s32 rt_copy_key_entry(s32 srcId, u32 srcAddress, s32 dstId, u32 dstAddress) {
    DmeNode *list;
    DmeEntry *src;
    DmeEntry *dst;

    list = dme_find_key_node(srcId);
    if (list == 0) {
        return -1;
    }
    src = rt_find_key_entry(list, srcAddress);
    if (src == 0) {
        return -1;
    }
    list = dme_find_key_node(dstId);
    if (list == 0) {
        return -1;
    }
    dst = rt_find_key_entry(list, dstAddress);
    if (dst == 0) {
        dst = rt_alloc_key_entry();
        dst->address = dstAddress;
        rt_append_key_entry(list, dst);
    }
    if (dme_key_empty(src->data) == 0) {
        rt_set_entry_key(dstId, dstAddress, src->data);
    }
    if (rt_key_bytes_empty(src->control) != 0) {
        return 0;
    }
    rt_set_entry_cipher(dstId, dstAddress, src->control);
    libc_memcpy(dst->primary, src->primary, 0x10C);
    libc_memcpy(dst->secondary, src->secondary, 0x10C);
    return 0;
}

/* Encrypt size bytes of data in place for the peer at address, with the best key that the node
 * of id holds. Return the header for the packet (the kind of key and the digest), or 0 when no
 * key fits. */
u32 rt_encode_packet(s32 id, u32 address, u8 *data, u32 size) {
    DmeBlock64 serverKey;
    DmeBlock64 serverUnused;
    DmeBlock64 key;
    DmeBlock64 unused;
    u32 hash;
    DmeNode *node;
    DmeEntry *entry = 0;
    u32 header = 0;

    node = dme_find_key_node(id);
    hash = 0;
    if (size != 0 && data != 0) {
        rt_sha1(data, size, &hash, 4);
        hash &= 0x1FFFFFFF;
    } else {
        size = 0;
    }
    if (node == 0) {
        return 0;
    }
    if (address == 0xFFFE && rt_key_bytes_empty(node->config) == 0) {
        header = (hash & 0x1FFFFFFF) | 0x20000000;
        if (size != 0) {
            rt_seeded_rc4_init(node->primary, node->config, header);
            rt_stream_cipher_encrypt(node->primary, data, size);
        }
        return header;
    }
    if (address == 0xFFFD) {
        rt_get_shared_key_blocks(&serverKey, &serverUnused);
        if (dme_key_empty(serverKey.words) == 0) {
            header = (hash & 0x1FFFFFFF) | 0x80000000;
            if (size != 0) {
                rt_public_transform(&serverKey, data, data, size);
            }
        }
        return header;
    }
    if (address != 0xFFFF || node->value != 0xFFFF) {
        entry = rt_find_key_entry(node, address);
    }
    if (entry == 0 && address != 0xFFFF) {
        /* No entry for a specific address: the header stays 0. */
    } else if (entry != 0 && rt_key_bytes_empty(entry->control) == 0) {
        header = (hash & 0x1FFFFFFF) | 0x60000000;
        if (size != 0) {
            rt_seeded_rc4_init(entry->primary, entry->control, header);
            rt_stream_cipher_encrypt(entry->primary, data, size);
        }
    } else if (rt_key_bytes_empty(node->config) == 0
               && (address == 0xFFFF || node->value != 0xFFFF || entry == 0
                   || dme_key_empty(entry->data) != 0)) {
        header = (hash & 0x1FFFFFFF) | 0x20000000;
        if (size != 0) {
            rt_seeded_rc4_init(node->primary, node->config, header);
            rt_stream_cipher_encrypt(node->primary, data, size);
        }
    } else if (entry != 0 && dme_key_empty(entry->data) == 0
               && (node->value == 0xFFFF || rt_key_bytes_empty(entry->control) != 0)) {
        header = (hash & 0x1FFFFFFF) | 0xE0000000;
        if (size != 0) {
            rt_public_transform(entry->data, data, data, size);
        }
    } else if (address != 0xFFFF && dme_key_empty(node->first) == 0 && node->value != 0xFFFF
               && (node->id == -1 || !(node->id & 0x80000000))) {
        rt_get_shared_key_blocks(&key, &unused);
        if (dme_key_empty(key.words) == 0) {
            header = (hash & 0x1FFFFFFF) | 0x80000000;
            if (size != 0) {
                rt_public_transform(&key, data, data, size);
            }
        }
    }
    return header;
}

/* Encrypts size bytes of data in place with the keys of node and entry. Returns the packet
   header (key kind and digest), or 0. */
u32 rt_encode_entry_packet(DmeNode *node, DmeEntry *entry, u8 *data, u32 size) {
    DmeBlock64 key;
    DmeBlock64 unused;
    u32 hash;
    u32 header = 0;

    hash = 0;
    if (size != 0 && data != 0) {
        rt_sha1(data, size, &hash, 4);
        hash &= 0x1FFFFFFF;
    } else {
        size = 0;
    }
    if (node == 0) {
        return 0;
    }
    if (entry != 0 && rt_key_bytes_empty(entry->control) == 0) {
        header = (hash & 0x1FFFFFFF) | 0x60000000;
        if (size != 0) {
            rt_seeded_rc4_init(entry->primary, entry->control, header);
            rt_stream_cipher_encrypt(entry->primary, data, size);
        }
    } else if (rt_key_bytes_empty(node->config) == 0
               && (node->value != 0xFFFF || entry == 0 || dme_key_empty(entry->data) != 0)) {
        header = (hash & 0x1FFFFFFF) | 0x20000000;
        if (size != 0) {
            rt_seeded_rc4_init(node->primary, node->config, header);
            rt_stream_cipher_encrypt(node->primary, data, size);
        }
    } else if (entry != 0 && dme_key_empty(entry->data) == 0
               && (node->value == 0xFFFF || rt_key_bytes_empty(entry->control) != 0)) {
        header = (hash & 0x1FFFFFFF) | 0xE0000000;
        if (size != 0) {
            rt_public_transform(entry->data, data, data, size);
        }
    } else if (entry->address != 0xFFFF && dme_key_empty(node->first) == 0 && node->value != 0xFFFF
               && (node->id == -1 || !(node->id & 0x80000000))) {
        rt_get_shared_key_blocks(&key, &unused);
        if (dme_key_empty(key.words) == 0) {
            header = (hash & 0x1FFFFFFF) | 0x80000000;
            if (size != 0) {
                rt_public_transform(&key, data, data, size);
            }
        }
    }
    return header;
}
