/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
typedef struct { s32 f0; union { s32 i; void *p; } type; } Asn1String;
typedef struct { s32 type; union { void *ptr; Asn1String *seq; } value; } Asn1Type;
extern void ERR_put_error(int, int, int, int, int);
extern void *d2i_ASN1_BIT_STRING(void *, u8 **, s64);
extern void *d2i_ASN1_INTEGER(void *, u8 **, s64);
extern void *d2i_asn1_object(void *, u8 **, s64);
extern void *d2i_ASN1_UTCTIME(void *, u8 **, s64);
extern s32 ASN1_get_object(u8 **pp, s64 *len, s32 *tagOut, s32 *classOut, s64 remain);
extern s32 ASN1_STRING_set(void *, u8 *, s32);
extern Asn1String *ASN1_OCTET_STRING_new(void);
extern void *d2i_ASN1_OCTET_STRING(void *, u8 **, s64);
extern Asn1Type *ASN1_TYPE_new(void);
extern void ASN1_TYPE_free(Asn1Type *);
extern void asn1_type_clear(Asn1Type *p);
extern void *d2i_ASN1_type_bytes(void *, u8 **, s64, s32);
extern void *d2i_ASN1_printable_string(void *, u8 **, s64);

/* Decodes any DER value into an ASN1_TYPE, dispatching on the tag; SET and SEQUENCE are kept as
   raw bytes. Returns it, or null on error. */
Asn1Type *d2i_ASN1_TYPE(Asn1Type **out, u8 **pp, s64 length) {
    u8 *header_end;
    s64 content_length;
    s32 tag;
    s32 tag_class;
    u8 *p;
    u8 *end;
    Asn1Type *value = NULL;

    if (out == NULL || *out == NULL) {
        if ((value = ASN1_TYPE_new()) == NULL) goto err;
    } else {
        value = *out;
    }

    p = *pp;
    header_end = p;
    end = p + length;
    if (ASN1_get_object(&header_end, &content_length, &tag, &tag_class, length) & 0x80) {
        goto err;
    }
    asn1_type_clear(value);

    switch (tag) {
    case 5:
        p = header_end;
        value->value.ptr = NULL;
        break;
    case 2:
        if ((value->value.ptr = d2i_ASN1_INTEGER(NULL, &p, end - p)) == NULL) goto err;
        break;
    case 3:
        if ((value->value.ptr = d2i_ASN1_BIT_STRING(NULL, &p, end - p)) == NULL) goto err;
        break;
    case 4:
        if ((value->value.ptr = d2i_ASN1_OCTET_STRING(NULL, &p, end - p)) == NULL) goto err;
        break;
    case 6:
        if ((value->value.ptr = d2i_asn1_object(NULL, &p, end - p)) == NULL) goto err;
        break;
    case 19:
        if ((value->value.ptr = d2i_ASN1_printable_string(NULL, &p, end - p)) == NULL) goto err;
        break;
    case 20:
        if ((value->value.ptr = d2i_ASN1_type_bytes(NULL, &p, end - p, 4)) == NULL) goto err;
        break;
    case 22:
        if ((value->value.ptr = d2i_ASN1_type_bytes(NULL, &p, end - p, 0x10)) == NULL) goto err;
        break;
    case 27:
        if ((value->value.ptr = d2i_ASN1_type_bytes(NULL, &p, end - p, 0x80)) == NULL) goto err;
        break;
    case 28:
        if ((value->value.ptr = d2i_ASN1_type_bytes(NULL, &p, end - p, 0x100)) == NULL) goto err;
        break;
    case 30:
        if ((value->value.ptr = d2i_ASN1_type_bytes(NULL, &p, end - p, 0x800)) == NULL) goto err;
        break;
    case 23:
        if ((value->value.ptr = d2i_ASN1_UTCTIME(NULL, &p, end - p)) == NULL) goto err;
        break;
    case 16:
    case 17:
        if (end - p < content_length) {
            ERR_put_error(0xD, 0x85, 0x89, 0, 0);
            goto err;
        }
        if ((value->value.seq = ASN1_OCTET_STRING_new()) == NULL) goto err;
        value->value.seq->type.i = tag;
        content_length += header_end - p;
        if (ASN1_STRING_set(value->value.seq, p, content_length) == 0) goto err;
        p += (s32)content_length;
        break;
    default:
        ERR_put_error(0xD, 0x85, 0x6A, 0, 0);
        goto err;
    }

    value->type = tag;
    if (out != NULL) {
        *out = value;
    }
    *pp = p;
    return value;

err:
    if (value != NULL && (out == NULL || *out != value)) {
        ASN1_TYPE_free(value);
    }
    return NULL;
}
