/* cflags: @ee29 -O2 -G0 */
#include "common.h"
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
extern void *func_L00_004FB200(void *buffer, u32 newSize, u32 oldSize);
extern void func_L00_004FB228(void *memory);
extern void *func_L00_004F9028(HashTable *table, void *key);
extern void func_L00_004F91D8(HashTable *table);
extern void func_L00_004F9350(HashTable *table);
extern HashNode **func_L00_004F9478(HashTable *table, s32 key, u64 *hash);

typedef struct PalMenuHandleObject PalMenuHandleObject;
typedef struct {
    u8 pad00[0x14];
    s32 (*f14)(PalMenuHandleObject *object);
} PalMenuHandleOps;

struct PalMenuHandleObject {
    PalMenuHandleOps *methods;
    u8 pad04[0x4C];
    s32 f50;
    u8 pad54[4];
};

extern void bn_mont_ctx_init(PalMenuHandleObject *object);

s32 func_L00_00539040(PalMenuHandleObject *object);

/* Allocates and initializes a Montgomery context and marks it as heap-owned; returns null on
   failure. */
PalMenuHandleObject *bn_mont_ctx_new(void)
{
    PalMenuHandleObject *mont = crypto_malloc(sizeof(*mont));

    if (mont == NULL) {
        return NULL;
    }
    bn_mont_ctx_init(mont);
    mont->f50 = 1;
    return mont;
}
