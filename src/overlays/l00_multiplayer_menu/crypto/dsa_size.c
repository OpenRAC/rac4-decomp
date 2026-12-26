/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    void *subprime;
} DsaKey;

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    s32 padC[5];
} Asn1Integer;

extern s32 bn_num_bits(void *);
extern s32 i2d_ASN1_INTEGER(Asn1Integer *, s32);
extern s32 ASN1_object_size(s32, s32, s32);

/* Returns the largest DER-encoded size of a DSA signature, worked out from the bit length of q. */
s32 dsa_size(DsaKey *dsa) {
    Asn1Integer integer;
    u8 buf[16];
    s32 bits;
    s32 integer_size;

    bits = bn_num_bits(dsa->subprime);
    integer.length = (bits + 7) / 8;
    integer.data = buf;
    integer.type = 2;
    buf[0] = 0xFF;
    integer_size = i2d_ASN1_INTEGER(&integer, 0);
    return ASN1_object_size(1, integer_size * 2, 16);
}
