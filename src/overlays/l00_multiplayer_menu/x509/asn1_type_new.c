#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 type;
    s32 value;
} Asn1Type;

extern void *crypto_malloc(s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* Allocates an 8 byte item and initialises it, or reports an error if the allocation fails. */
void *ASN1_TYPE_new(void) {
    Asn1Type *p = crypto_malloc(8);

    if (p == NULL) {
        s32 err[12];
        s32 *errp = &err[0];
        err[11] = 0xD6;
        ERR_put_error(0xD, 0x77, 0x21, 0, 0);
        return NULL;
    }

    p->type = -1;
    p->value = 0;
    return p;
}
