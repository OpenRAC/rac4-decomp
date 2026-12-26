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

extern void *crypto_malloc(s32 size);
extern void *crypto_realloc(void *buffer, u32 newSize, u32 oldSize);
extern void crypto_free(void *memory);
extern void *lh_delete(HashTable *table, void *key);
extern void lh_expand(HashTable *table);
extern void lh_contract(HashTable *table);
extern HashNode **lh_find_slot(HashTable *table, s32 key, u64 *hash);
#include "menu_entry_array.h"

typedef struct {
    MenuEntryArray *value;
    u32 f04;
} PalRegisteredEntries;

typedef struct {
    void *store;
    s32 f04;
    s32 certificate;
    s32 untrusted_chain;
    s32 depth;
    s32 f14;
    s32 f18;
    MenuEntryArray *chain;
    s32 error_depth;
    s32 error;
    s32 f28;
    PalRegisteredEntries entries;
} X509StoreContext;

extern MenuEntryArray *x509_store_ctx_ex_data_methods[];
extern s32 crypto_set_ex_index(s32 index, MenuEntryArray **table, s64 key, s32 a, s32 b, s32 c, s32 d);
extern void *libc_memset(void *, s32, u32);
extern void crypto_new_ex_data(MenuEntryArray *table, void *record, MenuEntryArray **entries);
extern void crypto_free_ex_data(MenuEntryArray *table, void *record, MenuEntryArray **entries);
extern void sk_pop_free(MenuEntryArray *array, MenuEntryRelease release);
extern void X509_free(void *entry);

/* Initializes a verification context for a store, a certificate and an untrusted chain: clears
   the working fields, sets the depth limit to 10 and creates its extra data. */
void X509_STORE_CTX_init(X509StoreContext *ctx, void *store, s32 cert, s32 untrusted)
{
    ctx->store = store;
    ctx->certificate = cert;
    ctx->f04 = 0;
    ctx->f14 = 0;
    ctx->f18 = 0;
    ctx->chain = NULL;
    ctx->error_depth = 0;
    ctx->error = 0;
    ctx->f28 = 0;
    ctx->untrusted_chain = untrusted;
    ctx->depth = 10;
    libc_memset(&ctx->entries, 0, sizeof(ctx->entries));
    crypto_new_ex_data(x509_store_ctx_ex_data_methods[0], ctx, &ctx->entries.value);
}
