/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 length;
    u8 *f4;
    u8 *data;
} Asn1Integer;

typedef struct {
    s32 f0;
    s32 version;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} DsaKey;

typedef struct {
    union { u8 *p; } cursor;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    union { s64 v; } remaining;
    u8 *end;
    u8 *mark;
    u8 **input;
    s32 error_line;
    s64 total_length;
    Asn1Integer *integer;
} Asn1ParseContext;

extern void func_005362F8(void *);
extern void ERR_put_error(int, int, int, int, int);
extern s32 dsa_new(void);
extern void dsa_free(void *);
extern void *d2i_ASN1_INTEGER(void *, void *, s64);
extern s32 asn1_Finish(void *object);
extern s32 asn1_GetSequence(void *arg0, void *arg1);
extern void *bn_bin2bn(unsigned char *s, int len, void *ret);

/* Decodes a DER DSA private key (version, p, q, g, public and private numbers) into a DSA
   object, reusing the one in out. Returns null and records an error on failure. */
DsaKey *d2i_dsa_private_key(DsaKey **out, u8 **cursor, s64 length) {
    Asn1ParseContext asn1;
    s32 reason;
    DsaKey *dsa;
    s64 remaining;

    reason = 0x82;
    asn1.total_length = length;
    asn1.f8 = 4;
    asn1.integer = 0;
    asn1.input = cursor;
    asn1.mark = *cursor;
    if (out && *out) {
        dsa = *out;
    } else {
        dsa = (DsaKey *)dsa_new();
        if (dsa == 0) {
            asn1.error_line = 0x26;
            goto fail;
        }
    }
    asn1.cursor.p = *cursor;
    remaining = asn1.total_length;
    asn1.end = remaining ? asn1.cursor.p + remaining : 0;
    if (asn1_GetSequence(&asn1, &asn1.total_length) == 0) {
        asn1.error_line = 0x29;
        goto fail;
    }
    asn1.mark = asn1.cursor.p;
    if (d2i_ASN1_INTEGER(&asn1.integer, &asn1, asn1.remaining.v) == 0) {
        asn1.error_line = 0x2A;
        goto fail;
    }
    asn1.remaining.v -= asn1.cursor.p - asn1.mark;
    if (asn1.integer->length == 0) {
        dsa->version = 0;
    } else {
        dsa->version = *asn1.integer->data;
    }
    asn1.mark = asn1.cursor.p;
    if (d2i_ASN1_INTEGER(&asn1.integer, &asn1, asn1.remaining.v) == 0) {
        asn1.error_line = 0x2E;
        goto fail;
    }
    asn1.remaining.v -= asn1.cursor.p - asn1.mark;
    dsa->fC = (s32)bn_bin2bn(asn1.integer->data, asn1.integer->length, (void *)dsa->fC);
    if (dsa->fC == 0) goto fail2;
    asn1.mark = asn1.cursor.p;
    if (d2i_ASN1_INTEGER(&asn1.integer, &asn1, asn1.remaining.v) == 0) {
        asn1.error_line = 0x30;
        goto fail;
    }
    asn1.remaining.v -= asn1.cursor.p - asn1.mark;
    dsa->f10 = (s32)bn_bin2bn(asn1.integer->data, asn1.integer->length, (void *)dsa->f10);
    if (dsa->f10 == 0) goto fail2;
    asn1.mark = asn1.cursor.p;
    if (d2i_ASN1_INTEGER(&asn1.integer, &asn1, asn1.remaining.v) == 0) {
        asn1.error_line = 0x32;
        goto fail;
    }
    asn1.remaining.v -= asn1.cursor.p - asn1.mark;
    dsa->f14 = (s32)bn_bin2bn(asn1.integer->data, asn1.integer->length, (void *)dsa->f14);
    if (dsa->f14 == 0) goto fail2;
    asn1.mark = asn1.cursor.p;
    if (d2i_ASN1_INTEGER(&asn1.integer, &asn1, asn1.remaining.v) == 0) {
        asn1.error_line = 0x34;
        goto fail;
    }
    asn1.remaining.v -= asn1.cursor.p - asn1.mark;
    dsa->f18 = (s32)bn_bin2bn(asn1.integer->data, asn1.integer->length, (void *)dsa->f18);
    if (dsa->f18 == 0) goto fail2;
    asn1.mark = asn1.cursor.p;
    if (d2i_ASN1_INTEGER(&asn1.integer, &asn1, asn1.remaining.v) == 0) {
        asn1.error_line = 0x37;
        goto fail;
    }
    asn1.remaining.v -= asn1.cursor.p - asn1.mark;
    dsa->f1C = (s32)bn_bin2bn(asn1.integer->data, asn1.integer->length, (void *)dsa->f1C);
    if (dsa->f1C == 0) goto fail2;
    func_005362F8(asn1.integer);
    asn1.integer = 0;
    if (asn1_Finish(&asn1) == 0) {
        asn1.error_line = 0x3D;
        goto fail;
    }
    *cursor = asn1.cursor.p;
    if (out) {
        *out = dsa;
    }
    return dsa;
fail2:
    reason = 0x803;
fail:
    ERR_put_error(0xD, 0x8A, reason, 0, 0);
    if (dsa && (!out || *out != dsa)) {
        dsa_free(dsa);
    }
    if (asn1.integer) {
        func_005362F8(asn1.integer);
    }
    return 0;
}
