/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_big_integer.h"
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

extern void *func_L00_004FACD8(s32 size);
extern void *func_L00_004FAD00(void *buffer, u32 newSize, u32 oldSize);
extern void func_L00_004FAD28(void *memory);
extern void *func_L00_004F8B28(HashTable *table, void *key);
extern void func_L00_004F8CD8(HashTable *table);
extern void func_L00_004F8E50(HashTable *table);
extern HashNode **func_L00_004F8F78(HashTable *table, s32 key, u64 *hash);

extern void *func_0011A518(void *, s32, u32);
extern void *func_0011A370(void *, const void *, u32);

extern u64 func_L00_0053BCF0(u64, u64, u64);
extern u64 func_0012FE48(u64, u64);

extern s32 func_L00_00520DC8(void *, s32, s32);

extern u64 func_00130480(u64, u64);
extern u64 func_0012FEB0(u64, u64);


u64 func_L00_00547068(const PalBigInteger *integer, s32 bit)
{
    s32 index;
    s32 position;
    if (bit >= 0) {
        index = bit / 64;
        position = bit % 64;
        if (index < integer->count) {
            goto found;
        }
    }
    return 0;
found:
    return (integer->words[index] >> position) & 1;
}
