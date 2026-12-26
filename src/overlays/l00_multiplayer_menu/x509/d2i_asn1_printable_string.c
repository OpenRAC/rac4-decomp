#include "common.h"
#include "names/levels.h"

// Call `d2i_ASN1_type_bytes` with the same arguments and 2.

extern void *d2i_ASN1_type_bytes(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* Decodes a string with type mask 2 (probably PrintableString). */
void *d2i_ASN1_printable_string(s32 out, s32 cursor, s32 length) {
    return d2i_ASN1_type_bytes(out, cursor, length, 2);
}
