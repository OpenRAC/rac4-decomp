/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
typedef struct HashNode {
    union {
        s32 i;
        void *p;
    } key;
    struct HashNode *next;
    u64 hash;
} HashNode;

typedef s32 (*HashCompare)(s32, s32);
typedef u64 (*HashFunction)(s32);

typedef struct HashTable {
    HashNode **buckets;
    HashCompare compare;
    HashFunction hash;
    u32 slotCount;
    u32 size;
    u32 minIndex;
    u32 altSize;
    u64 upperLoad;
    u64 lowerLoad;
    u64 itemCount;
    u64 splits;
    u64 grows;
    u64 merges;
    u64 shrinks;
    u64 lookups;
    u64 compares;
    u64 inserted;
    u64 replaced;
    u64 removed;
    u64 removeMisses;
    u64 hits;
    u64 misses;
    u64 probes;
    u32 allocationFailures;
} HashTable;

extern void *func_L00_004FB1D8(s32 size);
extern void *func_L00_004FB200(void *buffer, u32 newSize, u32 oldSize);
extern void func_L00_004FB228(void *memory);
extern void *func_L00_004F9028(HashTable *table, void *key);
extern void func_L00_004F91D8(HashTable *table);
extern void func_L00_004F9350(HashTable *table);
extern HashNode **func_L00_004F9478(HashTable *table, s32 key, u64 *hash);

#include "menu_node_pool.h"

extern s32 ber_node_table_grow(MenuNodePool *, u32);
extern void *libc_memset(void *, s32, u32);

void func_L00_005539B0(MenuNodePool *pool);

/* Checks that a node is a universal node of the expected tag with the right constructed bit for
   that tag. Returns 0 or 7. */
s32 ber_node_check_type(const MenuNode *node, s32 expected)
{
    s32 type = node->type;
    u32 flags;
    if (type == expected) {
        goto checkFlags;
    }
reject:
    return 7;
checkFlags:
    flags = node->flags;
    if (flags & 0xC0) {
        goto reject;
    }
    return ((u32)(type - 16) < 2) == ((flags >> 5) & 1) ? 0 : 7;
}

s32 func_L00_00554460(MenuNodePool *pool, u32 *index);
