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
extern void crypto_free(void *memory);
extern void *func_L00_004F9028(HashTable *table, void *key);
extern void func_L00_004F91D8(HashTable *table);
extern void func_L00_004F9350(HashTable *table);
extern HashNode **func_L00_004F9478(HashTable *table, s32 key, u64 *hash);

typedef struct CipherCtx CipherCtx;

typedef struct {
    u8 pad[0x18];
    void (*cleanup)(CipherCtx *);
} MenuBufferMethods;

struct CipherCtx {
    MenuBufferMethods *cipher;
    u8 pad[0x70];
    u32 data_size;
    void *cipher_data;
};

extern void *libc_memset(void *out, s32 value, u32 size);

void func_L00_0051A2C8(u8 *obj);

/* Runs the cipher's cleanup hook, wipes and frees the cipher data and clears the whole context. */
void evp_cipher_ctx_cleanup(CipherCtx *ctx) {
    MenuBufferMethods *cipher = ctx->cipher;
    void *buffer;

    if (cipher != NULL && cipher->cleanup != NULL) {
        cipher->cleanup(ctx);
    }
    buffer = ctx->cipher_data;
    if (buffer != NULL) {
        libc_memset(buffer, 0, ctx->data_size);
        crypto_free(ctx->cipher_data);
        ctx->cipher_data = NULL;
        ctx->data_size = 0;
    }
    libc_memset(ctx, 0, 0x90);
}

void func_L00_0051AB28(CipherCtx *owner);
