/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct {
    void *first;
    void *second;
} MenuPair;

extern void crypto_free(void *memory);
extern void asn1_object_free(void *object);
extern void ASN1_TYPE_free(void *object);

/* Frees both members, each with its own release function, then the pair. */
void x509_algor_free(MenuPair *pair)
{
    if (pair != NULL) {
        asn1_object_free(pair->first);
        ASN1_TYPE_free(pair->second);
        crypto_free(pair);
    }
}
