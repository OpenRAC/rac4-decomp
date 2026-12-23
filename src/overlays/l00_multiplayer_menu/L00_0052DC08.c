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
#include "menu_entry_array.h"

typedef struct {
    MenuEntryArray *value;
    u32 f04;
} PalRegisteredEntries;

typedef struct {
    void *f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    MenuEntryArray *f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    PalRegisteredEntries entries;
} PalRegisteredRecord;

extern MenuEntryArray *D_004A1B00[];
extern s32 func_L00_0051AA08(s32 index, MenuEntryArray **table, s64 key, s32 a, s32 b, s32 c, s32 d);
extern void *func_0011A518(void *, s32, u32);
extern void func_L00_0051AD48(MenuEntryArray *table, void *record, MenuEntryArray **entries);
extern void func_L00_0051AC70(MenuEntryArray *table, void *record, MenuEntryArray **entries);
extern void func_L00_00508310(MenuEntryArray *array, MenuEntryRelease release);
extern void func_L00_00530618(void *entry);

void func_L00_0052DC08(PalRegisteredRecord *record, void *first, s32 second, s32 third)
{
    record->f00 = first;
    record->f08 = second;
    record->f04 = 0;
    record->f14 = 0;
    record->f18 = 0;
    record->f1C = NULL;
    record->f20 = 0;
    record->f24 = 0;
    record->f28 = 0;
    record->f0C = third;
    record->f10 = 10;
    func_0011A518(&record->entries, 0, sizeof(record->entries));
    func_L00_0051AD48(D_004A1B00[0], record, &record->entries.value);
}
