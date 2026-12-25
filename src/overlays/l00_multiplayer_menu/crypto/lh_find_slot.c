/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"

extern u64 func_00130480(u64, u64);

typedef struct HashNode {
    union {
        s32 i;
        void *p;
    } key;
    struct HashNode *next;
    u64 hash;
} HashNode;

typedef struct {
    HashNode **buckets;
    s32 (*compare)(s32, s32);
    u64 (*hash)(s32);
    u8 padC[0x10 - 0xC];
    u32 size;
    u32 minIndex;
    u32 altSize;
    u8 pad1C[0x58 - 0x1C];
    u64 lookups;
    u64 compares;
    u8 pad68[0x98 - 0x68];
    u64 probes;
} HashTable;

/* Hashes `key`, stores the hash in `out_hash` and walks the bucket, returning the link that holds
   the match or the insertion point. */
HashNode **lh_find_slot(HashTable *table, s32 key, u64 *out_hash) {
    u64 hash = table->hash(key);
    u64 bucket;
    s32 (*compare)(s32, s32);
    HashNode **link;
    HashNode *node;

    table->lookups++;
    *out_hash = hash;
    bucket = func_00130480(hash, table->altSize);
    if (bucket < table->minIndex) {
        bucket = func_00130480(hash, table->size);
    }
    compare = table->compare;
    link = &table->buckets[(s32)bucket];
    node = *link;
    while (node != NULL) {
        table->probes++;
        if (node->hash == hash) {
            table->compares++;
            if (compare(node->key.i, key) == 0) {
                break;
            }
        }
        link = &node->next;
        node = node->next;
    }
    return link;
}
