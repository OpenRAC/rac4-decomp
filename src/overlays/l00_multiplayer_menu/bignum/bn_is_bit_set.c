/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_big_integer.h"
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

extern void *crypto_malloc(s32 size);
extern void *func_L00_004FAD00(void *buffer, u32 newSize, u32 oldSize);
extern void crypto_free(void *memory);
extern void *lh_delete(HashTable *table, void *key);
extern void lh_expand(HashTable *table);
extern void func_L00_004F8E50(HashTable *table);
extern HashNode **lh_find_slot(HashTable *table, s32 key, u64 *hash);

extern void *libc_memset(void *, s32, u32);
extern void *libc_memcpy(void *, const void *, u32);

extern u64 bn_div_words(u64, u64, u64);
extern u64 func_0012FE48(u64, u64);

extern s32 func_L00_00520DC8(void *, s32, s32);

extern u64 func_00130480(u64, u64);
extern u64 func_0012FEB0(u64, u64);


/* Returns the given bit of a big integer, or 0 when the index is out of range. */
u64 BN_is_bit_set(const PalBigInteger *integer, s32 bit)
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
