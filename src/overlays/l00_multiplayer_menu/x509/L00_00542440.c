/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct {
    void *first;
    void *second;
} MenuPair;

extern void crypto_free(void *memory);
extern void func_L00_00535898(void *object);
extern void ASN1_TYPE_free(void *object);

/* Frees both members, each with its own release function, then the pair. */
void func_L00_00542440(MenuPair *pair)
{
    if (pair != NULL) {
        func_L00_00535898(pair->first);
        ASN1_TYPE_free(pair->second);
        crypto_free(pair);
    }
}
