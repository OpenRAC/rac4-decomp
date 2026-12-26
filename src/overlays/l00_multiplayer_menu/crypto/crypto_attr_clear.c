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

typedef struct {
    void *f00;
    void *f04;
    s32 references;
    u32 length;
    u8 *data;
    u32 flags;
} PalMenuSharedObject;

typedef struct {
    u8 pad00[4];
    PalMenuSharedObject *shared;
} PalMenuObject;

typedef struct {
    s32 type;
    u8 pad04[8];
    void *data;
} PalMenuTypedResource;

typedef struct {
    u8 pad00[0xC];
    void *f0C;
    void *f10;
    void *f14;
} PalMenuResourceData;

extern void func_L00_00526710(void *data);
extern void func_L00_00519D88(void *data);
extern void func_L00_00519550(void *data);
extern void *libc_memset(void *buffer, s32 value, u32 size);

extern s32 func_L00_005364B0(s32, u32, s32);
extern void func_L00_00536308(u8 **, s32, u32, s32, s32);
extern void *libc_memcpy(void *, const void *, u32);

void func_L00_00535D98(PalMenuSharedObject *object);

void func_L00_0051CCA0(PalMenuObject *object);

s32 func_L00_0051D360(PalMenuTypedResource *resource);

void func_L00_0051D568(PalMenuTypedResource *resource);

/* Zero-fills a 0x18-byte attribute record. */
void crypto_attr_clear(void *attr)
{
    libc_memset(attr, 0, 0x18);
}

s32 func_L00_00535AD0(PalMenuSharedObject *object, u8 **destination);
