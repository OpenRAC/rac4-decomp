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

typedef struct MenuBufferOwner MenuBufferOwner;

typedef struct {
    u8 pad[0x18];
    void (*release)(MenuBufferOwner *);
} MenuBufferMethods;

struct MenuBufferOwner {
    MenuBufferMethods *methods;
    u8 pad[0x70];
    u32 size;
    void *buffer;
};

extern void *libc_memset(void *out, s32 value, u32 size);

/* Frees the flagged data strings of a 16-entry error state and then the state. */
void err_state_free(u8 *state) {
    s32 flags_end = (s32)(state + 0x108);
    void **data = (void **)(state + 0x88);
    s32 flags = (s32)(state + 0xC8);

    do {
        void *text = *data;

        if (text != NULL && (*(s32 *)flags & 1) != 0) {
            crypto_free(text);
            *data = NULL;
        }
        *(s32 *)flags = 0;
        flags += 4;
        data++;
    } while (flags < flags_end);

    crypto_free(state);
}

void func_L00_0051AB68(MenuBufferOwner *obj);

void func_L00_0051AB28(MenuBufferOwner *owner);
