/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

typedef struct PalEncodedValue PalEncodedValue;

extern PalEncodedValue *d2i_ASN1_type_bytes(PalEncodedValue **, u8 **, s64, u64);

/* Decodes a string of one of the text types (mask 0x1D16). */
PalEncodedValue *d2i_ASN1_text_string(PalEncodedValue **out, u8 **input, s64 limit)
{
    return d2i_ASN1_type_bytes(out, input, limit, 0x1D16);
}

/* Returns -1. */
s32 func_L00_00552310(s32 bufferAddress, s32 capacity, s8 *prompt, s32 verify)
{
    return -1;
}
