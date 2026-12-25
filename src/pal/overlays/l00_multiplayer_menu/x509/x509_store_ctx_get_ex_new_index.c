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

extern MenuEntryArray *x509_store_ctx_ex_data_methods[];
extern u32 D_004A1B04[];
extern s32 crypto_set_ex_index(s32 index, MenuEntryArray **table, s64 key, s32 a, s32 b, s32 c, s32 d);
extern void *libc_memset(void *, s32, u32);
extern void crypto_new_ex_data(MenuEntryArray *table, void *record, MenuEntryArray **entries);
extern void func_L00_0051B170(MenuEntryArray *table, void *record, MenuEntryArray **entries);
extern void func_L00_00508810(MenuEntryArray *array, MenuEntryRelease release);
extern void func_L00_00530B18(void *entry);

/* Registers a new extra-data slot for verification contexts with the given callbacks and returns
   its index. */
s32 X509_STORE_CTX_get_ex_new_index(s64 key, s32 a, s32 b, s32 c, s32 d)
{
    s32 index = D_004A1B04[0];

    D_004A1B04[0] = (u32)index + 1;
    return crypto_set_ex_index(index, x509_store_ctx_ex_data_methods, key, a, b, c, d);
}

/* Initializes a verification context for a store, a certificate and an untrusted chain: clears
   the working fields, sets the depth limit to 10 and creates its extra data. */
void X509_STORE_CTX_init(PalRegisteredRecord *ctx, void *store, s32 cert, s32 untrusted)
{
    ctx->f00 = store;
    ctx->f08 = cert;
    ctx->f04 = 0;
    ctx->f14 = 0;
    ctx->f18 = 0;
    ctx->f1C = NULL;
    ctx->f20 = 0;
    ctx->f24 = 0;
    ctx->f28 = 0;
    ctx->f0C = untrusted;
    ctx->f10 = 10;
    libc_memset(&ctx->entries, 0, sizeof(ctx->entries));
    crypto_new_ex_data(x509_store_ctx_ex_data_methods[0], ctx, &ctx->entries.value);
}

/* Releases the context's built certificate chain and its extra data. */
void X509_STORE_CTX_cleanup(PalRegisteredRecord *ctx)
{
    if (ctx->f1C != NULL) {
        func_L00_00508810(ctx->f1C, func_L00_00530B18);
        ctx->f1C = NULL;
    }
    func_L00_0051B170(x509_store_ctx_ex_data_methods[0], ctx, &ctx->entries.value);
    libc_memset(&ctx->entries, 0, sizeof(ctx->entries));
}

void func_L00_0052E188(PalRegisteredRecord *record)
{
    if (record->f1C != NULL) {
        X509_STORE_CTX_cleanup(record);
    }
    crypto_free(record);
}

/* Sets the chain depth limit of a verification context. */
void X509_STORE_CTX_set_depth(PalRegisteredRecord *ctx, s32 depth)
{
    ctx->f10 = depth;
}

/* Returns the error code of a verification context. */
s32 X509_STORE_CTX_get_error(const PalRegisteredRecord *ctx)
{
    return ctx->f24;
}

/* Sets the error code of a verification context. */
void X509_STORE_CTX_set_error(PalRegisteredRecord *ctx, s32 error)
{
    ctx->f24 = error;
}

/* Returns the chain depth at which the last verification error happened. */
s32 X509_STORE_CTX_get_error_depth(const PalRegisteredRecord *ctx)
{
    return ctx->f20;
}

/* Returns the word at offset 0x28 of the record. */
s32 func_L00_0052E248(const PalRegisteredRecord *record)
{
    return record->f28;
}
