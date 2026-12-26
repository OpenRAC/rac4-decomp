/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/parser_context.h"
#include "common.h"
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

typedef struct Type1 EncodedBits;
typedef struct {
    u8 pad00[0x14];
    void *f14;
} PalEncodedData;

typedef struct {
    void *f00;
    PalEncodedData *cert_info;
    s32 *signature_algorithm;
    EncodedBits *signature;
    u8 pad10[8];
    void *f18;
} X509Certificate;

extern void *X509_new(void);
extern void X509_free(s32 *);
extern s32 asn1_Finish(PalParserContext *);
extern s32 asn1_GetSequence(PalParserContext *, s64 *);
extern void asn1_add_error(u8 *, s32);
extern void *d2i_X509_CINF(PalEncodedData **, u8 **, s64);
extern void *d2i_X509_ALGOR(s32 **, u8 **, s64);
extern void *d2i_ASN1_BIT_STRING(EncodedBits **, u8 **, s64);
extern void *X509_NAME_oneline(void *, s32, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);

extern s32 i2d_X509_CINF(s32 *, u8 **);
extern s32 i2d_X509_ALGOR(s32 *, s32 *);
extern s32 i2d_ASN1_BIT_STRING(EncodedBits *, u8 **);
extern s32 ASN1_object_size(s32, s32, s32);
extern void ASN1_put_object(u8 **, s32, s32, s32, s32);

/* Encodes a certificate (to-be-signed part, signature algorithm, signature) as a DER SEQUENCE;
   writes through `output` when it is not null and returns the length. */
s32 i2d_X509(X509Certificate *certificate, u8 **output)
{
    u8 *pp_cursor;
    s32 content_length;
    s32 total_length;

    if (certificate == NULL) {
        return 0;
    }
    content_length = i2d_X509_CINF((s32 *)certificate->cert_info, NULL);
    content_length += i2d_X509_ALGOR(certificate->signature_algorithm, NULL);
    content_length += i2d_ASN1_BIT_STRING(certificate->signature, NULL);
    total_length = ASN1_object_size(1, content_length, 0x10);
    if (output == NULL) {
        return total_length;
    }
    pp_cursor = *output;
    ASN1_put_object(&pp_cursor, 1, content_length, 0x10, 0);
    i2d_X509_CINF((s32 *)certificate->cert_info, &pp_cursor);
    i2d_X509_ALGOR(certificate->signature_algorithm, (s32 *)&pp_cursor);
    i2d_ASN1_BIT_STRING(certificate->signature, &pp_cursor);
    *output = pp_cursor;
    return total_length;
}
