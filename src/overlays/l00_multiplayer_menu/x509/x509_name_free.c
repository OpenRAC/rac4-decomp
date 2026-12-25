/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing  */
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
extern void crypto_free(void *memory);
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

extern s32 i2d_X509_NAME_entries(PalStreamRecord *);
extern void *libc_memcpy(void *, const void *, u32);

s32 X509_NAME_new(PalStreamRecord *record, u8 **cursor);

typedef struct {
    u8 pad00[4];
    MenuEntryArray *entries;
    u8 pad08[4];
    void *bytes;
} X509Name;

extern void buf_mem_free(void *);
extern void func_L00_00508310(MenuEntryArray *, MenuEntryRelease);
extern void X509_NAME_ENTRY_free(void *);

/* Frees a distinguished name: its bytes buffer, its entries and the struct. */
void X509_NAME_free(X509Name *name)
{
    buf_mem_free(name->bytes);
    func_L00_00508310(name->entries, X509_NAME_ENTRY_free);
    crypto_free(name);
}
