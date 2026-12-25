/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    u8 *f4;
    u8 *f8;
} Type5;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} Dsa;

typedef struct {
    union { u8 *p; } f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    union { s64 v; } f18;
    u8 *f20;
    u8 *f24;
    u8 **f28;
    s32 f2C;
    s64 f30;
    Type5 *f38;
} Type4;

extern void func_005362F8(void *);
extern void ERR_put_error(int, int, int, int, int);
extern s32 func_L00_00519608(void);
extern void dsa_free(void *);
extern void *d2i_ASN1_INTEGER(void *, void *, s64);
extern s32 asn1_Finish(void *object);
extern s32 func_L00_005360B8(void *arg0, void *arg1);
extern void *bn_bin2bn(unsigned char *s, int len, void *ret);

/* Decodes a DER DSA private key (version, p, q, g, public and private numbers) into a DSA
   object, reusing the one in out. Returns null and records an error on failure. */
Dsa *d2i_dsa_private_key(Dsa **out, u8 **cursor, s64 length) {
    Type4 asn1;
    s32 reason;
    Dsa *dsa;
    s64 remaining;

    reason = 0x82;
    asn1.f30 = length;
    asn1.f8 = 4;
    asn1.f38 = 0;
    asn1.f28 = cursor;
    asn1.f24 = *cursor;
    if (out && *out) {
        dsa = *out;
    } else {
        dsa = (Dsa *)func_L00_00519608();
        if (dsa == 0) {
            asn1.f2C = 0x26;
            goto fail;
        }
    }
    asn1.f0.p = *cursor;
    remaining = asn1.f30;
    asn1.f20 = remaining ? asn1.f0.p + remaining : 0;
    if (func_L00_005360B8(&asn1, &asn1.f30) == 0) {
        asn1.f2C = 0x29;
        goto fail;
    }
    asn1.f24 = asn1.f0.p;
    if (d2i_ASN1_INTEGER(&asn1.f38, &asn1, asn1.f18.v) == 0) {
        asn1.f2C = 0x2A;
        goto fail;
    }
    asn1.f18.v -= asn1.f0.p - asn1.f24;
    if (asn1.f38->f0 == 0) {
        dsa->f4 = 0;
    } else {
        dsa->f4 = *asn1.f38->f8;
    }
    asn1.f24 = asn1.f0.p;
    if (d2i_ASN1_INTEGER(&asn1.f38, &asn1, asn1.f18.v) == 0) {
        asn1.f2C = 0x2E;
        goto fail;
    }
    asn1.f18.v -= asn1.f0.p - asn1.f24;
    dsa->fC = (s32)bn_bin2bn(asn1.f38->f8, asn1.f38->f0, (void *)dsa->fC);
    if (dsa->fC == 0) goto fail2;
    asn1.f24 = asn1.f0.p;
    if (d2i_ASN1_INTEGER(&asn1.f38, &asn1, asn1.f18.v) == 0) {
        asn1.f2C = 0x30;
        goto fail;
    }
    asn1.f18.v -= asn1.f0.p - asn1.f24;
    dsa->f10 = (s32)bn_bin2bn(asn1.f38->f8, asn1.f38->f0, (void *)dsa->f10);
    if (dsa->f10 == 0) goto fail2;
    asn1.f24 = asn1.f0.p;
    if (d2i_ASN1_INTEGER(&asn1.f38, &asn1, asn1.f18.v) == 0) {
        asn1.f2C = 0x32;
        goto fail;
    }
    asn1.f18.v -= asn1.f0.p - asn1.f24;
    dsa->f14 = (s32)bn_bin2bn(asn1.f38->f8, asn1.f38->f0, (void *)dsa->f14);
    if (dsa->f14 == 0) goto fail2;
    asn1.f24 = asn1.f0.p;
    if (d2i_ASN1_INTEGER(&asn1.f38, &asn1, asn1.f18.v) == 0) {
        asn1.f2C = 0x34;
        goto fail;
    }
    asn1.f18.v -= asn1.f0.p - asn1.f24;
    dsa->f18 = (s32)bn_bin2bn(asn1.f38->f8, asn1.f38->f0, (void *)dsa->f18);
    if (dsa->f18 == 0) goto fail2;
    asn1.f24 = asn1.f0.p;
    if (d2i_ASN1_INTEGER(&asn1.f38, &asn1, asn1.f18.v) == 0) {
        asn1.f2C = 0x37;
        goto fail;
    }
    asn1.f18.v -= asn1.f0.p - asn1.f24;
    dsa->f1C = (s32)bn_bin2bn(asn1.f38->f8, asn1.f38->f0, (void *)dsa->f1C);
    if (dsa->f1C == 0) goto fail2;
    func_005362F8(asn1.f38);
    asn1.f38 = 0;
    if (asn1_Finish(&asn1) == 0) {
        asn1.f2C = 0x3D;
        goto fail;
    }
    *cursor = asn1.f0.p;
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
    if (asn1.f38) {
        func_005362F8(asn1.f38);
    }
    return 0;
}
