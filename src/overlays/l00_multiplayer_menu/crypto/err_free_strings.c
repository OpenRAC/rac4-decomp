/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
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

typedef struct {
    u8 pad[4];
    HashTable *table;
    u8 pad08[0x1C];
    void (*releaseResource)(void *);
} Record;

extern Record crypto_lib_state;

Record *crypto_lib_state_get(void);
extern s32 crypto_lock(s32 code, s32 level, const char *file, s32 line);
extern void lh_free(HashTable *table);
extern const char str_err_c_2[];

/* Frees the error string hash table of the library globals under lock 1. */
void err_free_strings(void) {
    Record *globals;
    const char *source_file;
    HashTable *table;

    globals = crypto_lib_state_get();
    source_file = str_err_c_2;
    crypto_lock(9, 1, source_file, 0x13E);
    table = globals->table;
    if (table != NULL) {
        lh_free(table);
        globals->table = NULL;
    }
    crypto_lock(10, 1, source_file, 0x14D);
}

extern void func_L00_004F89C8(s32 group, s32 code, s32 reason, const char *file, s32 line);

/* Release typed resource data through the registered callback. */
void func_L00_00519D88(void *data);
