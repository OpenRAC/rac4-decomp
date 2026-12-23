/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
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

extern void func_L00_00526210(void *data);
extern void func_L00_00519888(void *data);
extern void func_L00_00519050(void *data);
extern void *func_0011A518(void *buffer, s32 value, u32 size);

extern s32 func_L00_00535FB0(s32, u32, s32);
extern void func_L00_00535E08(u8 **, s32, u32, s32, s32);
extern void *func_0011A370(void *, const void *, u32);

void func_L00_00535898(PalMenuSharedObject *object)
{
    if (object == NULL) {
        return;
    }
    if (object->flags & 4) {
        if (object->f00 != NULL) {
            func_L00_004FAD28(object->f00);
        }
        if (object->f04 != NULL) {
            func_L00_004FAD28(object->f04);
        }
        object->f04 = NULL;
        object->f00 = NULL;
    }
    if (object->flags & 8) {
        if (object->data != NULL) {
            func_L00_004FAD28(object->data);
        }
        object->data = NULL;
        object->length = 0;
    }
    if (object->flags & 1) {
        func_L00_004FAD28(object);
    }
}

s32 func_L00_0051CE60(PalMenuTypedResource *resource)
{
    if (resource->type == 0x74) {
        PalMenuResourceData *data = resource->data;
        if (data->f0C == NULL || data->f10 == NULL || data->f14 == NULL) {
            return 1;
        }
    }
    return 0;
}
