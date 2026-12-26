/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef union LongWord {
    s64 l;
    s32 w;
} LongWord;

typedef struct Asn1DecodeContext {
    s32 p;
    s32 eos;
    s32 error;
    s32 inf;
    s32 tag;
    s32 xclass;
    LongWord slen;
    s32 max;
    s32 q;
    s32 *pp;
    s32 line;
} Asn1DecodeContext;

typedef struct X509Pubkey {
    s32 algorithm;
    s32 public_key_bits;
    s32 pkey;
} X509Pubkey;

extern void ERR_put_error(int, int, int, int, int);
extern void evp_pkey_free(s32 object);
extern X509Pubkey *X509_PUBKEY_new(void);
extern void X509_PUBKEY_free(X509Pubkey *);
extern s32 d2i_ASN1_BIT_STRING(void *, Asn1DecodeContext *, s64);
extern s32 asn1_Finish(void *object);
extern s32 asn1_GetSequence(Asn1DecodeContext *arg0, s64 *arg1);
extern void asn1_add_error(s32 arg0, s32 arg1);
extern s32 d2i_X509_ALGOR(X509Pubkey *, Asn1DecodeContext *, s64);

/* Decodes a DER public key record (algorithm, then key BIT STRING) into *out or a new object,
   and drops any cached key. Returns the object, or null after reporting an error. */
X509Pubkey *d2i_X509_PUBKEY(X509Pubkey **out, s32 *pp, s64 length) {
    Asn1DecodeContext c;
    s64 remaining;
    X509Pubkey *public_key;

    remaining = length;
    c.error = 4;
    c.pp = pp;
    c.q = *pp;
    if (out != NULL && *out != NULL) {
        public_key = *out;
    } else {
        public_key = X509_PUBKEY_new();
        if (public_key == NULL) {
            c.line = 0x2F;
            goto fail;
        }
    }
    c.p = *pp;
    c.max = remaining ? *pp + (s32)remaining : 0;
    if (asn1_GetSequence(&c, &remaining) == 0) {
        c.line = 0x32;
        goto fail;
    }
    c.q = c.p;
    if (d2i_X509_ALGOR(public_key, &c, c.slen.l) == 0) {
        c.line = 0x33;
        goto fail;
    }
    c.slen.l -= c.p - c.q;
    c.q = c.p;
    if (d2i_ASN1_BIT_STRING(&public_key->public_key_bits, &c, c.slen.l) == 0) {
        c.line = 0x34;
        goto fail;
    }
    c.slen.l -= c.p - c.q;
    if (public_key->pkey != 0) {
        evp_pkey_free(public_key->pkey);
        public_key->pkey = 0;
    }
    if (asn1_Finish(&c) == 0) {
        c.line = 0x3A;
        goto fail;
    }
    *pp = c.p;
    if (out != NULL) {
        *out = public_key;
    }
    return public_key;
fail:
    ERR_put_error(0xD, 0xAA, c.error, 0, 0);
    asn1_add_error(*pp, c.q - *pp);
    if (public_key != NULL && (out == NULL || *out != public_key)) {
        X509_PUBKEY_free(public_key);
    }
    return NULL;
}
