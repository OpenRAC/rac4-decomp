/* cflags: @ee296 -O2 -G0 */
#include "common.h"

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

extern void func_L00_004FAD28(void *memory);
extern void *func_L00_004F8B28(HashTable *table, void *key);
extern void func_L00_004F8CD8(HashTable *table);
extern void func_L00_004F8E50(HashTable *table);
extern HashNode **func_L00_004F8F78(HashTable *table, s32 key, u64 *hash);

typedef struct {
    void *data;
    u32 length;
    void (*release)(void *);
} PalMethodBuffer;

extern void func_L00_005332F8(void *, s32, u32);
extern void func_00403440(void *);

void func_L00_00533220(PalMethodBuffer *object)
{
    if (object->release != NULL) {
        object->release(object->data);
    }
    func_L00_005332F8(object->data, 0, object->length);
    object->length = 0;
    func_00403440(object->data);
}
