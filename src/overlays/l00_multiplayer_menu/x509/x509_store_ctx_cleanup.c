/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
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
    MenuEntryArray *chain;
    s32 f20;
    s32 f24;
    s32 f28;
    PalRegisteredEntries entries;
} X509StoreContext;

extern MenuEntryArray *x509_store_ctx_ex_data_methods[];
extern u32 x509_store_ctx_ex_data_count[];
extern s32 func_L00_0051AF08(s32 index, MenuEntryArray **table, s64 key, s32 a, s32 b, s32 c, s32 d);
extern void *libc_memset(void *, s32, u32);
extern void func_L00_0051B248(MenuEntryArray *table, void *record, MenuEntryArray **entries);
extern void crypto_free_ex_data(MenuEntryArray *table, void *record, MenuEntryArray **entries);
extern void sk_pop_free(MenuEntryArray *array, MenuEntryRelease release);
extern void X509_free(void *entry);

s32 func_L00_0052DFE0(s64 key, s32 a, s32 b, s32 c, s32 d);

void func_L00_0052E108(X509StoreContext *record, void *first, s32 second, s32 third);

/* Releases the context's built certificate chain and its extra data. */
void X509_STORE_CTX_cleanup(X509StoreContext *ctx)
{
    if (ctx->chain != NULL) {
        sk_pop_free(ctx->chain, X509_free);
        ctx->chain = NULL;
    }
    crypto_free_ex_data(x509_store_ctx_ex_data_methods[0], ctx, &ctx->entries.value);
    libc_memset(&ctx->entries, 0, sizeof(ctx->entries));
}

void func_L00_0052E188(X509StoreContext *record);

void func_L00_0052E228(X509StoreContext *record, s32 value);

s32 func_L00_0052E230(const X509StoreContext *record);

void func_L00_0052E238(X509StoreContext *record, s32 value);

s32 func_L00_0052E240(const X509StoreContext *record);

s32 func_L00_0052E248(const X509StoreContext *record);
