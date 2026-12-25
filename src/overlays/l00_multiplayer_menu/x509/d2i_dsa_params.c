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
} Type3;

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
    s64 f30;
    Type3 *f38;
} Type4;

extern void func_005362F8(void *);
extern void ERR_put_error(int, int, int, int, int);
extern s32 func_L00_00519608(void);
extern void dsa_free(void *);
extern void *d2i_ASN1_INTEGER(void *, void *, s64);
extern s32 asn1_Finish(void *object);
extern s32 func_L00_005360B8(void *arg0, void *arg1);
extern void *bn_bin2bn(unsigned char *s, int len, void *ret);

/* Decodes three integers from a DER sequence into a new or given key object, advancing the input
   pointer. Returns null on a parse or allocation error. */
Type3 *d2i_dsa_params(Type3 **out_key, u8 **input, s64 length) {
    Type4 st;
    s32 error_code;
    Type3 *key;
    s64 len;

    error_code = 4;
    st.f30 = length;
    st.f38 = 0;
    st.f28 = input;
    st.f24 = *input;
    st.f8 = error_code;
    if (out_key && *out_key) {
        key = *out_key;
    } else {
        key = (Type3 *)func_L00_00519608();
        if (key == 0) {
            st.f2C = 0x25;
            goto fail;
        }
    }
    st.f0 = *input;
    len = st.f30;
    st.f20 = len ? st.f0 + len : 0;
    if (func_L00_005360B8(&st, &st.f30) == 0) {
        st.f2C = 0x28;
        goto fail;
    }
    st.f24 = st.f0;
    if (d2i_ASN1_INTEGER(&st.f38, &st, st.f18.v) == 0) {
        st.f2C = 0x29;
        goto fail;
    }
    st.f18.v -= st.f0 - st.f24;
    key->fC = (s32)bn_bin2bn((unsigned char *)st.f38->f8, st.f38->f0, (void *)key->fC);
    if (key->fC == 0) goto fail2;
    st.f24 = st.f0;
    if (d2i_ASN1_INTEGER(&st.f38, &st, st.f18.v) == 0) {
        st.f2C = 0x2B;
        goto fail;
    }
    st.f18.v -= st.f0 - st.f24;
    key->f10 = (s32)bn_bin2bn((unsigned char *)st.f38->f8, st.f38->f0, (void *)key->f10);
    if (key->f10 == 0) goto fail2;
    st.f24 = st.f0;
    if (d2i_ASN1_INTEGER(&st.f38, &st, st.f18.v) == 0) {
        st.f2C = 0x2D;
        goto fail;
    }
    st.f18.v -= st.f0 - st.f24;
    key->f14 = (s32)bn_bin2bn((unsigned char *)st.f38->f8, st.f38->f0, (void *)key->f14);
    if (key->f14 == 0) goto fail2;
    func_005362F8(st.f38);
    if (asn1_Finish(&st) == 0) {
        st.f2C = 0x32;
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
    ERR_put_error(0xD, 0x89, error_code, 0, 0);
    if (key && (!out_key || *out_key != key)) {
        dsa_free(key);
    }
    if (st.f38) {
        func_005362F8(st.f38);
    }
    return 0;
}
