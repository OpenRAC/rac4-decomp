/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing  */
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

extern void *func_L00_004FB1D8(s32 size);
extern void *func_L00_004FB200(void *buffer, u32 newSize, u32 oldSize);
extern void func_L00_004FAD28(void *memory);
extern void *func_L00_004F9028(HashTable *table, void *key);
extern void func_L00_004F91D8(HashTable *table);
extern void func_L00_004F9350(HashTable *table);
extern HashNode **func_L00_004F9478(HashTable *table, s32 key, u64 *hash);

#include "menu_entry_array.h"

typedef struct {
    s32 length;
    const u8 *data;
} PalStreamSpan;
typedef struct {
    u8 pad00[8];
    s32 needsEncoding;
    PalStreamSpan *encoded;
} PalStreamRecord;

extern s32 func_L00_00536448(PalStreamRecord *);
extern void *func_0011A370(void *, const void *, u32);

s32 func_L00_005368C0(PalStreamRecord *record, u8 **cursor);

typedef struct {
    u8 pad00[4];
    MenuEntryArray *entries;
    u8 pad08[4];
    void *data;
} PalRecordEntryStorage;

extern void func_L00_00516F68(void *);
extern void func_L00_00508310(MenuEntryArray *, MenuEntryRelease);
extern void func_L00_00536A10(void *);

void func_L00_00536958(PalRecordEntryStorage *storage)
{
    func_L00_00516F68(storage->data);
    func_L00_00508310(storage->entries, func_L00_00536A10);
    func_L00_004FAD28(storage);
}
