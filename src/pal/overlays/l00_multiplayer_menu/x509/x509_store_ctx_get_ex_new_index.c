/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "menu_entry_array.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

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
extern u32 x509_store_ctx_ex_data_count[];
extern s32 crypto_set_ex_index(s32 index, MenuEntryArray **table, s64 key, s32 a, s32 b, s32 c, s32 d);
extern void *libc_memset(void *, s32, u32);
extern void crypto_new_ex_data(MenuEntryArray *table, void *record, MenuEntryArray **entries);
extern void crypto_free_ex_data_pal(MenuEntryArray *table, void *record, MenuEntryArray **entries);
extern void sk_pop_free_pal(MenuEntryArray *array, MenuEntryRelease release);
extern void X509_free_pal(void *entry);

/* Registers a new extra-data slot for verification contexts with the given callbacks and returns
   its index. */
s32 X509_STORE_CTX_get_ex_new_index(s64 key, s32 a, s32 b, s32 c, s32 d)
{
    s32 index = x509_store_ctx_ex_data_count[0];

    x509_store_ctx_ex_data_count[0] = (u32)index + 1;
    return crypto_set_ex_index(index, x509_store_ctx_ex_data_methods, key, a, b, c, d);
}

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

/* Releases the context's built certificate chain and its extra data. */
void X509_STORE_CTX_cleanup(X509StoreContext *ctx)
{
    if (ctx->chain != NULL) {
        sk_pop_free_pal(ctx->chain, X509_free_pal);
        ctx->chain = NULL;
    }
    crypto_free_ex_data_pal(x509_store_ctx_ex_data_methods[0], ctx, &ctx->entries.value);
    libc_memset(&ctx->entries, 0, sizeof(ctx->entries));
}

void X509_STORE_CTX_free(X509StoreContext *record)
{
    if (record->chain != NULL) {
        X509_STORE_CTX_cleanup(record);
    }
    crypto_free(record);
}

/* Sets the chain depth limit of a verification context. */
void X509_STORE_CTX_set_depth(X509StoreContext *ctx, s32 depth)
{
    ctx->depth = depth;
}

/* Returns the error code of a verification context. */
s32 X509_STORE_CTX_get_error(const X509StoreContext *ctx)
{
    return ctx->error;
}

/* Sets the error code of a verification context. */
void X509_STORE_CTX_set_error(X509StoreContext *ctx, s32 error)
{
    ctx->error = error;
}

/* Returns the chain depth at which the last verification error happened. */
s32 X509_STORE_CTX_get_error_depth(const X509StoreContext *ctx)
{
    return ctx->error_depth;
}

/* Returns the word at offset 0x28 of the record. */
s32 func_L00_0052E248(const X509StoreContext *record)
{
    return record->f28;
}
