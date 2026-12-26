/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct Asn1Type {
    s32 type;
    s32 value;
} Asn1Type;

typedef struct Asn1String {
    s32 length;
    s32 type;
    u8 *data;
} Asn1String;

extern void *libc_memcpy(u8 *, u8 *, s32);
extern s32 func_00536A58(void *arg0, u8 **arg1);
extern s32 i2d_ASN1_BIT_STRING(void *a, u8 **pp);
extern s32 i2d_ASN1_INTEGER(s32, u8 **);
extern s32 i2d_ASN1_OBJECT(s32, void *);
extern s32 i2d_ASN1_UTCTIME(s32 arg0, s32 arg1);
extern void ASN1_put_object(u8 **pp, s32 constructed, s32 length, s32 tag, s32 xclass);
extern s32 i2d_ASN1_bytes(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

// Dispatches on the item's tag to the matching writer and returns the length it gives back.
s32 i2d_ASN1_TYPE(Asn1Type *a, u8 **pp)
{
    s32 ret = 0;

    if (a == NULL) return 0;

    switch (a->type) {
    case 5:
        if (pp != NULL)
            ASN1_put_object(pp, 0, 0, 5, 0);
        ret = 2;
        break;
    case 2:
    case 0x102:
        ret = i2d_ASN1_INTEGER(a->value, pp);
        break;
    case 3:
        ret = i2d_ASN1_BIT_STRING((void *)a->value, pp);
        break;
    case 4:
        ret = func_00536A58((void *)a->value, pp);
        break;
    case 6:
        ret = i2d_ASN1_OBJECT(a->value, pp);
        break;
    case 0x13:
        ret = i2d_ASN1_bytes(a->value, (s32)pp, 0x13, 0);
        break;
    case 0x14:
        ret = i2d_ASN1_bytes(a->value, (s32)pp, 0x14, 0);
        break;
    case 0x16:
        ret = i2d_ASN1_bytes(a->value, (s32)pp, 0x16, 0);
        break;
    case 0x1B:
        ret = i2d_ASN1_bytes(a->value, (s32)pp, 0x1B, 0);
        break;
    case 0x1C:
        ret = i2d_ASN1_bytes(a->value, (s32)pp, 0x1C, 0);
        break;
    case 0x1E:
        ret = i2d_ASN1_bytes(a->value, (s32)pp, 0x1E, 0);
        break;
    case 0x17:
        ret = i2d_ASN1_UTCTIME(a->value, (s32)pp);
        break;
    case 0x10:
    case 0x11:
        if ((Asn1String *)a->value == NULL)
            ret = 0;
        else {
            ret = ((Asn1String *)a->value)->length;
            if (pp != NULL) {
                libc_memcpy(*pp, ((Asn1String *)a->value)->data, ret);
                *pp += ret;
            }
        }
        break;
    }
    return ret;
}
