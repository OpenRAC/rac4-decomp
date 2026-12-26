/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004DF4A8 (src/levels/39_multiplayer_menu/L39_004DF158.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 top;
    s32 dmax;
    s32 d;
    s32 neg;
} BigNumber;
typedef struct {
    s32 pad;
    s32 version;
    s32 write_params;
    BigNumber *p;
    BigNumber *q;
    BigNumber *g;
} DsaKey;
typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    s64 flags;
} ASN1_STRING;

extern s32 bn_num_bits(BigNumber *);
extern s32 ASN1_object_size(s32, s32, s32);
extern void ASN1_put_object(u8 **, s32, s32, s32, s32);
extern void *crypto_malloc(s32);
extern void crypto_free(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 BN_bn2bin(BigNumber *, u8 *);
extern s32 i2d_ASN1_INTEGER(ASN1_STRING *, u8 **);

/* Encode the DSA parameters at cursor or measure them for a null cursor. Return
 * the DER byte count, zero for absent params or -1 on allocation failure. */
s32 i2d_dsa_params(DsaKey *params, u8 **cursor)
{
    BigNumber *numbers[3];
    ASN1_STRING integer;
    u32 bits, i, content_len = 0, len, max = 0;
    s32 encoded_len, result = -1;
    u8 *next;

    if (params == 0) {
        return 0;
    }
    numbers[0] = params->p;
    numbers[1] = params->q;
    numbers[2] = params->g;

    for (i = 0; i < 3; i++) {
        if (numbers[i] == 0) {
            continue;
        }
        bits = bn_num_bits(numbers[i]);
        len = (bits == 0) ? 0 : ((bits / 8) + 1);
        if (len > max) {
            max = len;
        }
        len = ASN1_object_size(0, len, numbers[i]->neg ? 0x102 : 2);
        content_len += len;
    }

    encoded_len = ASN1_object_size(1, content_len, 16);
    if (cursor == 0) {
        return encoded_len;
    }

    next = *cursor;
    ASN1_put_object(&next, 1, content_len, 16, 0);

    integer.type = 2;
    integer.data = crypto_malloc(max + 4);
    if (integer.data == 0) {
        ERR_put_error(13, 0xB2, 0x21, 0, 0);
        goto err;
    }

    for (i = 0; i < 3; i++) {
        if (numbers[i] == 0) {
            continue;
        }
        integer.length = BN_bn2bin(numbers[i], integer.data);
        i2d_ASN1_INTEGER(&integer, &next);
    }
    crypto_free(integer.data);
    result = encoded_len;
err:
    *cursor = next;
    return result;
}
