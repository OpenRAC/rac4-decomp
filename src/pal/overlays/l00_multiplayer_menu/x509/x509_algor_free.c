/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F40C8. */
#include "pal/l00_hash_table.h"
#include "names/pal/levels.h"

typedef struct PalMenuSharedObject PalMenuSharedObject;

typedef struct {
    PalMenuSharedObject *first;
    void *second;
} PalMenuObjectPair;

extern void asn1_object_free(PalMenuSharedObject *);
extern void ASN1_TYPE_free(s32);

void x509_algor_free(PalMenuObjectPair *pair)
{
    if (pair != NULL) {
        asn1_object_free(pair->first);
        ASN1_TYPE_free((s32)pair->second);
        crypto_free(pair);
    }
}
