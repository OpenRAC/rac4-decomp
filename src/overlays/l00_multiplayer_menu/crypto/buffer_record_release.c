/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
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

extern void crypto_free(void *memory);
extern void *lh_delete(HashTable *table, void *key);
extern void lh_expand(HashTable *table);
extern void func_L00_004F8E50(HashTable *table);
extern HashNode **lh_find_slot(HashTable *table, s32 key, u64 *hash);

typedef struct {
    void *data;
    u32 length;
    void (*release)(void *);
} BufferRecord;

extern void mem_set_checked_mp_menu(void *, s32, u32);
extern void lib_free(void *);

/* Releases a buffer record: runs its callback on the data, zeroes the data, clears the length
   and frees it. */
void buffer_record_release(BufferRecord *record)
{
    if (record->release != NULL) {
        record->release(record->data);
    }
    mem_set_checked_mp_menu(record->data, 0, record->length);
    record->length = 0;
    lib_free(record->data);
}
