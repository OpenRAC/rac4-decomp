/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_0050A178). */
/* OpenSSL's d2i_ASN1_bytes (crypto/asn1/a_bytes.c) */
typedef struct {
    u8 *p;
    s32 eos;
    s32 error;
    s32 inf;
    s32 tag;
    s32 xclass;
    long slen;
    u8 *max;
    u8 *q;
    u8 **pp;
    s32 line;
} Asn1ParseContext;

typedef struct {
    u32 length;
    s32 type;
    u8 *data;
} Asn1String;

extern s32 ASN1_get_object(u8 **, long *, s32 *, s32 *, long);
extern void *ASN1_OCTET_STRING_new(void);
extern void *crypto_malloc(s32);
extern void *libc_memcpy(void *, const void *, unsigned int);
extern void crypto_free(void *);
extern void ASN1_STRING_free(void *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 asn1_collate_primitive(void *, void *);

/* Decodes a string with an expected tag and class, joining the pieces of a constructed encoding,
   into a new or given object. Returns null after recording an error. */
s32 d2i_ASN1_bytes(s32 out, s32 cursor, s32 available, s32 expected_tag, s32 expected_class) {
    Asn1String **a = (Asn1String **)out;
    u8 **pp = (u8 **)cursor;
    long length = available;
    Asn1String *ret = 0;
    u8 *p, *s;
    long len;
    s32 inf, tag, xclass;
    s32 i = 0;

    if (a == 0 || *a == 0) {
        if ((ret = ASN1_OCTET_STRING_new()) == 0) {
            return 0;
        }
    } else {
        ret = *a;
    }

    p = *pp;
    inf = ASN1_get_object(&p, &len, &tag, &xclass, length);
    if ((inf & 0x80) || len > length - (p - *pp)) {
        i = 0x65;
        goto err;
    }

    if (tag != expected_tag) {
        i = 0x95;
        goto err;
    }

    if (inf & 0x20) {
        Asn1ParseContext c;

        c.pp = pp;
        c.p = p;
        c.inf = inf;
        c.slen = len;
        c.tag = expected_tag;
        c.xclass = expected_class;
        c.max = (length == 0) ? 0 : (p + length);
        if (!asn1_collate_primitive(ret, &c)) {
            goto err;
        } else {
            p = c.p;
        }
    } else {
        if (len != 0) {
            if (ret->length < len + 1 || ret->data == 0) {
                if (ret->data != 0) {
                    crypto_free(ret->data);
                }
                s = crypto_malloc((s32)len + 1);
                if (s == 0) {
                    i = 0x21;
                    goto err;
                }
            } else {
                s = ret->data;
            }
            libc_memcpy(s, p, (s32)len);
            s[len] = '\0';
            p += len;
        } else {
            s = 0;
            if (ret->data != 0) {
                crypto_free(ret->data);
            }
        }

        ret->length = (s32)len;
        ret->data = s;
        ret->type = expected_tag;
    }

    if (a != 0) {
        *a = ret;
    }
    *pp = p;
    return (s32)ret;
err:
    if (ret != 0 && (a == 0 || *a != ret)) {
        ASN1_STRING_free(ret);
    }
    ERR_put_error(13, 0x7E, i, 0, 0);
    return 0;
}
