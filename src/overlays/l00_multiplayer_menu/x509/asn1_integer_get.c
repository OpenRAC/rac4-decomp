/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004F9728 */

typedef struct Asn1Integer {
    u32 length;
    s32 type;
    u8 *data;
} Asn1Integer;

/* Reads a big-endian integer of type 2 (0x102 when negative); 0xFFFFFFFF if longer than 8 bytes. */
unsigned long ASN1_INTEGER_get(Asn1Integer *arg0) {
    s32 neg = 0;
    unsigned long v = 0;
    u32 i;

    if (arg0 == 0) {
        return 0;
    }
    i = arg0->type;
    if (i == 0x102) {
        neg = 1;
    } else if (i != 2) {
        return 0;
    }
    if (arg0->length > 8) {
        return 0xFFFFFFFFUL;
    }
    if (arg0->data == 0) {
        return 0;
    }
    for (i = 0; i < arg0->length; i++) {
        v <<= 8;
        v |= arg0->data[i];
    }
    return neg ? -v : v;
}
