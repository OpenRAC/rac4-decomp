/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0015DC28, func_0015DC68, func_0015E3D0, func_0015E448, func_0015E550, func_0015E718 and func_0015EFC0.
 * The callers only match when the key test and the entry allocator are compiled in the same file. */
#include "common.h"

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

extern DmeNode *func_01EA90F0(s32);
extern DmeEntry *func_01EB3028(DmeNode *, u32);
extern void func_01EB2FF0(DmeNode *, DmeEntry *);
extern s32 func_01EB32F8(s32, u32, const void *);
extern void func_01EAE2C0(void *, const void *);
extern s32 func_01EA8F98(const u32 *);
extern s32 func_01EA94D0(void *, s64);
extern void func_01EB30C8(const void *, u32, void *, u32);
extern void func_01EB4A28(DmeBlock64 *, DmeBlock64 *);
extern void func_01EAE360(void *, const u8 *, u32);
extern void func_01EAE460(void *, u8 *, u32);
extern void func_01EAE710(const void *, const void *, void *, u32);
extern void *func_0011A370(void *, const void *, u32);
extern void *func_0011A518(void *, s32, u32);

/* Returns 1 when there is no key or its 64 bytes are all zero. */
s32 func_01EB2EE0(const u8 *key) {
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

DmeEntry *func_01EB2F20(void) {
    DmeEntry *block;
    DmeEntry *node;

    func_01EA94D0(&block, sizeof(DmeEntry));
    node = block;
    if (node != 0) {
        node->prev = 0;
        node->padC = 1;
        node->next = 0;
        node->data = 0;
        node->primary = 0;
        node->secondary = 0;
        node->control = 0;
        node->address = 0;
    }
    return node;
}

s32 func_01EB3628(s32 first, s32 second, u8 *out) {
    DmeNode *node = func_01EA90F0(first);

    if (out != 0) {
        if (node != 0 && func_01EB2EE0(node->config) == 0) {
            func_0011A370(out, node->config, 0x40);
            return 0;
        }
        func_0011A518(out, 0, 0x40);
    }
    return -1;
}

s32 func_01EB36A0(s32 id, u32 address, const void *key) {
    DmeNode *node;
    DmeEntry *entry;

    node = func_01EA90F0(id);
    if (node == 0) {
        return -1;
    }
    if (func_01EB2EE0(key) != 0) {
        return -1;
    }
    entry = func_01EB3028(node, address);
    if (entry == 0) {
        entry = func_01EB2F20();
        entry->address = address;
        func_01EB2FF0(node, entry);
    }
    if (entry->control == 0) {
        func_01EA94D0(&entry->control, 0x40);
    }
    if (entry->primary == 0) {
        func_01EA94D0(&entry->primary, 0x10C);
    }
    if (entry->secondary == 0) {
        func_01EA94D0(&entry->secondary, 0x10C);
    }
    func_0011A370(entry->control, key, 0x40);
    func_01EAE2C0(entry->primary, key);
    func_01EAE2C0(entry->secondary, key);
    return 0;
}

s32 func_01EB37A8(s32 id, u32 key, u8 *out) {
    DmeNode *table = func_01EA90F0(id);
    DmeEntry *entry;

    if (table == 0) {
        return -1;
    }
    if (out == 0) {
        return -1;
    }
    entry = func_01EB3028(table, key);
    if (entry == 0 || func_01EB2EE0(entry->control) != 0) {
        func_0011A518(out, 0, 0x40);
        return -1;
    }
    func_0011A370(out, entry->control, 0x40);
    return 0;
}

s32 func_01EB3970(s32 srcId, u32 srcAddress, s32 dstId, u32 dstAddress) {
    DmeNode *list;
    DmeEntry *src;
    DmeEntry *dst;

    list = func_01EA90F0(srcId);
    if (list == 0) {
        return -1;
    }
    src = func_01EB3028(list, srcAddress);
    if (src == 0) {
        return -1;
    }
    list = func_01EA90F0(dstId);
    if (list == 0) {
        return -1;
    }
    dst = func_01EB3028(list, dstAddress);
    if (dst == 0) {
        dst = func_01EB2F20();
        dst->address = dstAddress;
        func_01EB2FF0(list, dst);
    }
    if (func_01EA8F98(src->data) == 0) {
        func_01EB32F8(dstId, dstAddress, src->data);
    }
    if (func_01EB2EE0(src->control) != 0) {
        return 0;
    }
    func_01EB36A0(dstId, dstAddress, src->control);
    func_0011A370(dst->primary, src->primary, 0x10C);
    func_0011A370(dst->secondary, src->secondary, 0x10C);
    return 0;
}

/* Encrypt size bytes of data in place for the peer at address, with the best key that the node
 * of id holds. Return the header for the packet (the kind of key and the digest), or 0 when no
 * key fits. */
u32 func_01EB3F68(s32 id, u32 address, u8 *data, u32 size) {
    DmeBlock64 serverKey;
    DmeBlock64 serverUnused;
    DmeBlock64 key;
    DmeBlock64 unused;
    u32 hash;
    DmeNode *node;
    DmeEntry *entry = 0;
    u32 header = 0;

    node = func_01EA90F0(id);
    hash = 0;
    if (size != 0 && data != 0) {
        func_01EB30C8(data, size, &hash, 4);
        hash &= 0x1FFFFFFF;
    } else {
        size = 0;
    }
    if (node == 0) {
        return 0;
    }
    if (address == 0xFFFE && func_01EB2EE0(node->config) == 0) {
        header = (hash & 0x1FFFFFFF) | 0x20000000;
        if (size != 0) {
            func_01EAE360(node->primary, node->config, header);
            func_01EAE460(node->primary, data, size);
        }
        return header;
    }
    if (address == 0xFFFD) {
        func_01EB4A28(&serverKey, &serverUnused);
        if (func_01EA8F98(serverKey.words) == 0) {
            header = (hash & 0x1FFFFFFF) | 0x80000000;
            if (size != 0) {
                func_01EAE710(&serverKey, data, data, size);
            }
        }
        return header;
    }
    if (address != 0xFFFF || node->value != 0xFFFF) {
        entry = func_01EB3028(node, address);
    }
    if (entry == 0 && address != 0xFFFF) {
        /* No entry for a specific address: the header stays 0. */
    } else if (entry != 0 && func_01EB2EE0(entry->control) == 0) {
        header = (hash & 0x1FFFFFFF) | 0x60000000;
        if (size != 0) {
            func_01EAE360(entry->primary, entry->control, header);
            func_01EAE460(entry->primary, data, size);
        }
    } else if (func_01EB2EE0(node->config) == 0
               && (address == 0xFFFF || node->value != 0xFFFF || entry == 0
                   || func_01EA8F98(entry->data) != 0)) {
        header = (hash & 0x1FFFFFFF) | 0x20000000;
        if (size != 0) {
            func_01EAE360(node->primary, node->config, header);
            func_01EAE460(node->primary, data, size);
        }
    } else if (entry != 0 && func_01EA8F98(entry->data) == 0
               && (node->value == 0xFFFF || func_01EB2EE0(entry->control) != 0)) {
        header = (hash & 0x1FFFFFFF) | 0xE0000000;
        if (size != 0) {
            func_01EAE710(entry->data, data, data, size);
        }
    } else if (address != 0xFFFF && func_01EA8F98(node->first) == 0 && node->value != 0xFFFF
               && (node->id == -1 || !(node->id & 0x80000000))) {
        func_01EB4A28(&key, &unused);
        if (func_01EA8F98(key.words) == 0) {
            header = (hash & 0x1FFFFFFF) | 0x80000000;
            if (size != 0) {
                func_01EAE710(&key, data, data, size);
            }
        }
    }
    return header;
}

u32 func_01EB42C0(DmeNode *node, DmeEntry *entry, u8 *data, u32 size) {
    DmeBlock64 key;
    DmeBlock64 unused;
    u32 hash;
    u32 header = 0;

    hash = 0;
    if (size != 0 && data != 0) {
        func_01EB30C8(data, size, &hash, 4);
        hash &= 0x1FFFFFFF;
    } else {
        size = 0;
    }
    if (node == 0) {
        return 0;
    }
    if (entry != 0 && func_01EB2EE0(entry->control) == 0) {
        header = (hash & 0x1FFFFFFF) | 0x60000000;
        if (size != 0) {
            func_01EAE360(entry->primary, entry->control, header);
            func_01EAE460(entry->primary, data, size);
        }
    } else if (func_01EB2EE0(node->config) == 0
               && (node->value != 0xFFFF || entry == 0 || func_01EA8F98(entry->data) != 0)) {
        header = (hash & 0x1FFFFFFF) | 0x20000000;
        if (size != 0) {
            func_01EAE360(node->primary, node->config, header);
            func_01EAE460(node->primary, data, size);
        }
    } else if (entry != 0 && func_01EA8F98(entry->data) == 0
               && (node->value == 0xFFFF || func_01EB2EE0(entry->control) != 0)) {
        header = (hash & 0x1FFFFFFF) | 0xE0000000;
        if (size != 0) {
            func_01EAE710(entry->data, data, data, size);
        }
    } else if (entry->address != 0xFFFF && func_01EA8F98(node->first) == 0 && node->value != 0xFFFF
               && (node->id == -1 || !(node->id & 0x80000000))) {
        func_01EB4A28(&key, &unused);
        if (func_01EA8F98(key.words) == 0) {
            header = (hash & 0x1FFFFFFF) | 0x80000000;
            if (size != 0) {
                func_01EAE710(&key, data, data, size);
            }
        }
    }
    return header;
}
