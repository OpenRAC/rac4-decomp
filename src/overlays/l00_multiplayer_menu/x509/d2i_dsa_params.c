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
} DsaKey;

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
    s64 total_length;
    DsaKey *integer;
} Asn1ParseContext;

extern void func_005362F8(void *);
extern void ERR_put_error(int, int, int, int, int);
extern s32 dsa_new(void);
extern void dsa_free(void *);
extern void *d2i_ASN1_INTEGER(void *, void *, s64);
extern s32 asn1_Finish(void *object);
extern s32 asn1_GetSequence(void *arg0, void *arg1);
extern void *bn_bin2bn(unsigned char *s, int len, void *ret);

/* Decodes three integers from a DER sequence into a new or given key object, advancing the input
   pointer. Returns null on a parse or allocation error. */
DsaKey *d2i_dsa_params(DsaKey **out_key, u8 **input, s64 length) {
    Asn1ParseContext st;
    s32 error_code;
    DsaKey *key;
    s64 len;

    error_code = 4;
    st.total_length = length;
    st.integer = 0;
    st.input = input;
    st.mark = *input;
    st.f8 = error_code;
    if (out_key && *out_key) {
        key = *out_key;
    } else {
        key = (DsaKey *)dsa_new();
        if (key == 0) {
            st.error_line = 0x25;
            goto fail;
        }
    }
    st.cursor = *input;
    len = st.total_length;
    st.end = len ? st.cursor + len : 0;
    if (asn1_GetSequence(&st, &st.total_length) == 0) {
        st.error_line = 0x28;
        goto fail;
    }
    st.mark = st.cursor;
    if (d2i_ASN1_INTEGER(&st.integer, &st, st.remaining.v) == 0) {
        st.error_line = 0x29;
        goto fail;
    }
    st.remaining.v -= st.cursor - st.mark;
    key->fC = (s32)bn_bin2bn((unsigned char *)st.integer->f8, st.integer->f0, (void *)key->fC);
    if (key->fC == 0) goto fail2;
    st.mark = st.cursor;
    if (d2i_ASN1_INTEGER(&st.integer, &st, st.remaining.v) == 0) {
        st.error_line = 0x2B;
        goto fail;
    }
    st.remaining.v -= st.cursor - st.mark;
    key->f10 = (s32)bn_bin2bn((unsigned char *)st.integer->f8, st.integer->f0, (void *)key->f10);
    if (key->f10 == 0) goto fail2;
    st.mark = st.cursor;
    if (d2i_ASN1_INTEGER(&st.integer, &st, st.remaining.v) == 0) {
        st.error_line = 0x2D;
        goto fail;
    }
    st.remaining.v -= st.cursor - st.mark;
    key->f14 = (s32)bn_bin2bn((unsigned char *)st.integer->f8, st.integer->f0, (void *)key->f14);
    if (key->f14 == 0) goto fail2;
    func_005362F8(st.integer);
    if (asn1_Finish(&st) == 0) {
        st.error_line = 0x32;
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
    ERR_put_error(0xD, 0x89, error_code, 0, 0);
    if (key && (!out_key || *out_key != key)) {
        dsa_free(key);
    }
    if (st.integer) {
        func_005362F8(st.integer);
    }
    return 0;
}
