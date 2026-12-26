#include "common.h"
#include "names/levels.h"

// Call `ASN1_STRING_type_new`(4).

extern void *ASN1_STRING_type_new(s32 arg0);

/* Allocates an empty OCTET STRING (type 4). */
void *ASN1_OCTET_STRING_new(void) {
    return ASN1_STRING_type_new(4);
}
