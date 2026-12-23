/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/parser_context.h"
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

typedef struct Type1 EncodedBits;
typedef struct {
    u8 pad00[0x14];
    void *f14;
} PalEncodedData;

typedef struct {
    void *f00;
    PalEncodedData *f04;
    s32 *f08;
    EncodedBits *f0C;
    u8 pad10[8];
    void *f18;
} PalEncodedRecord;

extern void *func_L00_00530560(void);
extern void func_L00_00530618(s32 *);
extern s32 func_L00_00536038(PalParserContext *);
extern s32 func_L00_005360B8(PalParserContext *, s64 *);
extern void func_L00_00536348(u8 *, s32);
extern void *func_L00_0052EBF8(PalEncodedData **, u8 **, s64);
extern void *func_L00_005421E0(s32 **, u8 **, s64);
extern void *func_L00_00534998(EncodedBits **, u8 **, s64);
extern void *func_L00_00508610(void *, s32, s32);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);

extern s32 func_L00_0052E950(s32 *, u8 **);
extern s32 func_L00_00542110(s32 *, s32 *);
extern s32 func_L00_00534888(EncodedBits *, u8 **);
extern s32 func_L00_00535FB0(s32, s32, s32);
extern void func_L00_00535E08(u8 **, s32, s32, s32, s32);

s32 func_L00_00530260(PalEncodedRecord *object, u8 **output)
{
    u8 *cursor;
    s32 length;
    s32 result;

    if (object == NULL) {
        return 0;
    }
    length = func_L00_0052E950((s32 *)object->f04, NULL);
    length += func_L00_00542110(object->f08, NULL);
    length += func_L00_00534888(object->f0C, NULL);
    result = func_L00_00535FB0(1, length, 0x10);
    if (output == NULL) {
        return result;
    }
    cursor = *output;
    func_L00_00535E08(&cursor, 1, length, 0x10, 0);
    func_L00_0052E950((s32 *)object->f04, &cursor);
    func_L00_00542110(object->f08, (s32 *)&cursor);
    func_L00_00534888(object->f0C, &cursor);
    *output = cursor;
    return result;
}
