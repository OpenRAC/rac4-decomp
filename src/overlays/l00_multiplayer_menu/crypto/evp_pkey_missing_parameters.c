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

extern void *crypto_malloc(s32 size);
extern void *func_L00_004FAD00(void *buffer, u32 newSize, u32 oldSize);
extern void crypto_free(void *memory);
extern void *lh_delete(HashTable *table, void *key);
extern void lh_expand(HashTable *table);
extern void func_L00_004F8E50(HashTable *table);
extern HashNode **lh_find_slot(HashTable *table, s32 key, u64 *hash);

typedef struct {
    void *f00;
    void *f04;
    s32 references;
    u32 length;
    u8 *data;
    u32 flags;
} PalMenuSharedObject;

typedef struct {
    u8 pad00[4];
    PalMenuSharedObject *shared;
} PalMenuObject;

typedef struct {
    s32 type;
    u8 pad04[8];
    void *key;
} PalMenuTypedResource;

typedef struct {
    u8 pad00[0xC];
    void *f0C;
    void *f10;
    void *f14;
} PalMenuResourceData;

extern void rsa_free(void *data);
extern void dsa_free(void *data);
extern void dh_free(void *data);
extern void *libc_memset(void *buffer, s32 value, u32 size);

extern s32 ASN1_object_size(s32, u32, s32);
extern void ASN1_put_object(u8 **, s32, u32, s32, s32);
extern void *libc_memcpy(void *, const void *, u32);

/* Frees the parts of an ASN.1 object that its flags mark as dynamic: the two names, the data and
   the object itself. */
void func_L00_00535898(PalMenuSharedObject *object)
{
    if (object == NULL) {
        return;
    }
    if (object->flags & 4) {
        if (object->f00 != NULL) {
            crypto_free(object->f00);
        }
        if (object->f04 != NULL) {
            crypto_free(object->f04);
        }
        object->f04 = NULL;
        object->f00 = NULL;
    }
    if (object->flags & 8) {
        if (object->data != NULL) {
            crypto_free(object->data);
        }
        object->data = NULL;
        object->length = 0;
    }
    if (object->flags & 1) {
        crypto_free(object);
    }
}

/* Returns 1 if a DSA key lacks p, q or g, else 0. */
s32 evp_pkey_missing_parameters(PalMenuTypedResource *pkey)
{
    if (pkey->type == 0x74) {
        PalMenuResourceData *dsa = pkey->key;
        if (dsa->f0C == NULL || dsa->f10 == NULL || dsa->f14 == NULL) {
            return 1;
        }
    }
    return 0;
}
