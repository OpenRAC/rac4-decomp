/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
} DsaKey;

typedef struct {
    s32 length;
    s32 f4;
    u8 *data;
} Asn1Integer;

typedef struct {
    u8 *cursor;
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
} Asn1ParseContext;

extern void func_005362F8(void *);
extern void ERR_put_error(int, int, int, int, int);
extern s32 dsa_new(void);
extern void dsa_free(void *);
extern void *d2i_ASN1_INTEGER(void *, void *, s64);
extern s32 asn1_Finish(void *object);
extern s32 asn1_GetSequence(void *arg0, void *arg1);
extern void *bn_bin2bn(unsigned char *s, int len, void *ret);

/* Decodes a public key from DER: either a lone integer or a sequence of four integers, into a
   new or given key object. Returns null on error. */
DsaKey *d2i_dsa_public_key(DsaKey **out_key, u8 **input, s64 length) {
    Asn1ParseContext st;
    Asn1Integer *integer;
    s32 error_code;
    DsaKey *key;

    error_code = 0x82;
    st.f8 = 4;
    integer = 0;
    st.input = input;
    st.mark = *input;
    if (out_key && *out_key) {
        key = *out_key;
    } else {
        key = (DsaKey *)dsa_new();
        if (key == 0) {
            st.error_line = 0x24;
            goto fail;
        }
    }
    st.cursor = *input;
    st.end = length ? st.cursor + length : 0;
    if (length != 0 && (*st.cursor & ~0x20) == 2) {
        st.remaining.v = length;
        st.mark = st.cursor;
        if (d2i_ASN1_INTEGER(&integer, &st, st.remaining.v) == 0) {
            st.error_line = 0x2B;
            goto fail;
        }
        st.remaining.v -= st.cursor - st.mark;
        if ((key->f18 = (s32)bn_bin2bn(integer->data, integer->length, (void *)key->f18)) == 0) goto fail2;
        key->f8 = 0;
    } else {
        if (asn1_GetSequence(&st, &length) == 0) {
            st.error_line = 0x32;
            goto fail;
        }
        st.mark = st.cursor;
        if (d2i_ASN1_INTEGER(&integer, &st, st.remaining.v) == 0) {
            st.error_line = 0x33;
            goto fail;
        }
        st.remaining.v -= st.cursor - st.mark;
        if ((key->f18 = (s32)bn_bin2bn(integer->data, integer->length, (void *)key->fC)) == 0) goto fail2;
        st.mark = st.cursor;
        if (d2i_ASN1_INTEGER(&integer, &st, st.remaining.v) == 0) {
            st.error_line = 0x38;
            goto fail;
        }
        st.remaining.v -= st.cursor - st.mark;
        if ((key->fC = (s32)bn_bin2bn(integer->data, integer->length, (void *)key->fC)) == 0) goto fail2;
        st.mark = st.cursor;
        if (d2i_ASN1_INTEGER(&integer, &st, st.remaining.v) == 0) {
            st.error_line = 0x3B;
            goto fail;
        }
        st.remaining.v -= st.cursor - st.mark;
        if ((key->f10 = (s32)bn_bin2bn(integer->data, integer->length, (void *)key->f10)) == 0) goto fail2;
        st.mark = st.cursor;
        if (d2i_ASN1_INTEGER(&integer, &st, st.remaining.v) == 0) {
            st.error_line = 0x3E;
            goto fail;
        }
        st.remaining.v -= st.cursor - st.mark;
        if ((key->f14 = (s32)bn_bin2bn(integer->data, integer->length, (void *)key->f14)) == 0) goto fail2;
        key->f8 = 1;
    }
    func_005362F8(integer);
    integer = 0;
    if (asn1_Finish(&st) == 0) {
        st.error_line = 0x46;
        goto fail;
    }
    *input = st.cursor;
    if (out_key) {
        *out_key = key;
    }
    return key;
fail2:
    error_code = 0x803;
fail:
    ERR_put_error(0xD, 0x8B, error_code, 0, 0);
    if (key && (!out_key || *out_key != key)) {
        dsa_free(key);
    }
    if (integer) {
        func_005362F8(integer);
    }
    return 0;
}
