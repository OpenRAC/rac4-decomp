/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    void *f10;
} Arg519978;

typedef struct {
    s32 f0;
    s32 f4;
    u8 *f8;
    s32 padC[5];
} Desc519978;

extern s32 bn_num_bits(void *);
extern s32 i2d_ASN1_INTEGER(Desc519978 *, s32);
extern s32 ASN1_object_size(s32, s32, s32);

/* Returns the largest DER-encoded size of a DSA signature, worked out from the bit length of q. */
s32 dsa_size(Arg519978 *dsa) {
    Desc519978 integer;
    u8 buf[16];
    s32 bits;
    s32 integer_size;

    bits = bn_num_bits(dsa->f10);
    integer.f0 = (bits + 7) / 8;
    integer.f8 = buf;
    integer.f4 = 2;
    buf[0] = 0xFF;
    integer_size = i2d_ASN1_INTEGER(&integer, 0);
    return ASN1_object_size(1, integer_size * 2, 16);
}
