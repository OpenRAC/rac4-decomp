#include "common.h"
#include "names/levels.h"

s32 d2i_ASN1_type_bytes(s32, s32, s32, s32);

/* Decodes a DER string of one of the text types (mask 0x1D16) with d2i_ASN1_type_bytes.
 * Parameters: out the optional string, cursor the read pointer, length the bytes available. */
void *d2i_ASN1_text_string(s32 out, s32 cursor, s32 length) {
    return d2i_ASN1_type_bytes(out, cursor, length, 0x1D16);
}
