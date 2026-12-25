/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

s32 func_004FAD28(s32);
s32 asn1_type_clear();

/* Frees an ASN1_TYPE's content and then the object; null is ignored. */
void ASN1_TYPE_free(s32 value) {
    if (value != 0) {
        asn1_type_clear();
        func_004FAD28(value);
    }
}
