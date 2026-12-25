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
} Type3;

typedef struct {
    s32 f0;
    s32 f4;
    u8 *f8;
} Type5;

typedef struct {
    u8 *f0;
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
} Type4;

extern void func_005362F8(void *);
extern void ERR_put_error(int, int, int, int, int);
extern s32 func_L00_00519608(void);
extern void dsa_free(void *);
extern void *d2i_ASN1_INTEGER(void *, void *, s64);
extern s32 asn1_Finish(void *object);
extern s32 func_L00_005360B8(void *arg0, void *arg1);
extern void *bn_bin2bn(unsigned char *s, int len, void *ret);

/* Decodes a public key from DER: either a lone integer or a sequence of four integers, into a
   new or given key object. Returns null on error. */
Type3 *d2i_dsa_public_key(Type3 **out_key, u8 **input, s64 length) {
    Type4 st;
    Type5 *integer;
    s32 error_code;
    Type3 *key;

    error_code = 0x82;
    st.f8 = 4;
    integer = 0;
    st.f28 = input;
    st.f24 = *input;
    if (out_key && *out_key) {
        key = *out_key;
    } else {
        key = (Type3 *)func_L00_00519608();
        if (key == 0) {
            st.f2C = 0x24;
            goto fail;
        }
    }
    st.f0 = *input;
    st.f20 = length ? st.f0 + length : 0;
    if (length != 0 && (*st.f0 & ~0x20) == 2) {
        st.f18.v = length;
        st.f24 = st.f0;
        if (d2i_ASN1_INTEGER(&integer, &st, st.f18.v) == 0) {
            st.f2C = 0x2B;
            goto fail;
        }
        st.f18.v -= st.f0 - st.f24;
        if ((key->f18 = (s32)bn_bin2bn(integer->f8, integer->f0, (void *)key->f18)) == 0) goto fail2;
        key->f8 = 0;
    } else {
        if (func_L00_005360B8(&st, &length) == 0) {
            st.f2C = 0x32;
            goto fail;
        }
        st.f24 = st.f0;
        if (d2i_ASN1_INTEGER(&integer, &st, st.f18.v) == 0) {
            st.f2C = 0x33;
            goto fail;
        }
        st.f18.v -= st.f0 - st.f24;
        if ((key->f18 = (s32)bn_bin2bn(integer->f8, integer->f0, (void *)key->fC)) == 0) goto fail2;
        st.f24 = st.f0;
        if (d2i_ASN1_INTEGER(&integer, &st, st.f18.v) == 0) {
            st.f2C = 0x38;
            goto fail;
        }
        st.f18.v -= st.f0 - st.f24;
        if ((key->fC = (s32)bn_bin2bn(integer->f8, integer->f0, (void *)key->fC)) == 0) goto fail2;
        st.f24 = st.f0;
        if (d2i_ASN1_INTEGER(&integer, &st, st.f18.v) == 0) {
            st.f2C = 0x3B;
            goto fail;
        }
        st.f18.v -= st.f0 - st.f24;
        if ((key->f10 = (s32)bn_bin2bn(integer->f8, integer->f0, (void *)key->f10)) == 0) goto fail2;
        st.f24 = st.f0;
        if (d2i_ASN1_INTEGER(&integer, &st, st.f18.v) == 0) {
            st.f2C = 0x3E;
            goto fail;
        }
        st.f18.v -= st.f0 - st.f24;
        if ((key->f14 = (s32)bn_bin2bn(integer->f8, integer->f0, (void *)key->f14)) == 0) goto fail2;
        key->f8 = 1;
    }
    func_005362F8(integer);
    integer = 0;
    if (asn1_Finish(&st) == 0) {
        st.f2C = 0x46;
        goto fail;
    }
    *input = st.f0;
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
