/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct {
    u64 *words;
    s32 count;
    s32 capacity;
    s32 negative;
    s32 flags;
} PalBigInteger;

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

extern PalBigInteger *bn_expand(PalBigInteger *, s32);
extern void *libc_memset(void *, s32, u32);
extern void *libc_memcpy(void *, const void *, u32);

/* Copy the limbs and sign into an existing integer, growing it as needed. */
PalBigInteger *func_L00_005388D0(PalBigInteger *destination, const PalBigInteger *source);

/* Zeroes a whole bignum struct, leaving an empty number. */
void bn_init(PalBigInteger *bn)
{
    libc_memset(bn, 0, sizeof(*bn));
}

extern u64 func_L00_0053C1F0(u64, u64, u64);
extern u64 func_0012FE48(u64, u64);

/* Divide the limbs in place by one word and return the remainder. */
u64 func_L00_005395E0(PalBigInteger *value, u64 divisor);

extern s32 func_L00_005212C8(void *, s32, s32);
extern void *bn_bin2bn(u8 *, s32, void *);

/* Read a padded byte string and import its adjusted bits into an integer. */
s32 func_L00_0053C068(PalBigInteger *integer, void *stream, s32 bits, s32 leadingPair, s32 odd);

extern u64 func_00130480(u64, u64);
extern u64 func_0012FEB0(u64, u64);

/* Use the Euclidean algorithm to compute the coefficient modulo the given word. */
u64 func_L00_00547270(u64 modulus);

extern const s8 bn_nibble_bit_lengths_l00[];

/* Count the significant bits in a word using the nibble-width table. */
s32 func_L00_00547370(u64 value);

u64 func_L00_00547568(const PalBigInteger *integer, s32 bit);

s32 func_L00_005475C0(void);
