/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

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
} Type2;

typedef struct {
    u32 length;
    s32 type;
    u8 *data;
} Type3;

extern s32 func_L00_00535C18(u8 **, long *, s32 *, s32 *, long);
extern void *func_L00_00536270(void);
extern void *func_L00_004FACD8(s32);
extern void *func_0011A370(void *, const void *, unsigned int);
extern void func_L00_004FAD28(void *);
extern void func_L00_005362F8(void *);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern s32 func_L00_005461D8(void *, void *);

s32 func_L00_00545F88(s32 arg0, s32 arg1, s32 arg2, s32 Ptag, s32 Pclass) {
    Type3 **a = (Type3 **)arg0;
    u8 **pp = (u8 **)arg1;
    long length = arg2;
    Type3 *ret = 0;
    u8 *p, *s;
    long len;
    s32 inf, tag, xclass;
    s32 i = 0;

    if (a == 0 || *a == 0) {
        if ((ret = func_L00_00536270()) == 0) {
            return 0;
        }
    } else {
        ret = *a;
    }

    p = *pp;
    inf = func_L00_00535C18(&p, &len, &tag, &xclass, length);
    if ((inf & 0x80) || len > length - (p - *pp)) {
        i = 0x65;
        goto err;
    }

    if (tag != Ptag) {
        i = 0x95;
        goto err;
    }

    if (inf & 0x20) {
        Type2 c;

        c.pp = pp;
        c.p = p;
        c.inf = inf;
        c.slen = len;
        c.tag = Ptag;
        c.xclass = Pclass;
        c.max = (length == 0) ? 0 : (p + length);
        if (!func_L00_005461D8(ret, &c)) {
            goto err;
        } else {
            p = c.p;
        }
    } else {
        if (len != 0) {
            if (ret->length < len + 1 || ret->data == 0) {
                if (ret->data != 0) {
                    func_L00_004FAD28(ret->data);
                }
                s = func_L00_004FACD8((s32)len + 1);
                if (s == 0) {
                    i = 0x21;
                    goto err;
                }
            } else {
                s = ret->data;
            }
            func_0011A370(s, p, (s32)len);
            s[len] = '\0';
            p += len;
        } else {
            s = 0;
            if (ret->data != 0) {
                func_L00_004FAD28(ret->data);
            }
        }

        ret->length = (s32)len;
        ret->data = s;
        ret->type = Ptag;
    }

    if (a != 0) {
        *a = ret;
    }
    *pp = p;
    return (s32)ret;
err:
    if (ret != 0 && (a == 0 || *a != ret)) {
        func_L00_005362F8(ret);
    }
    func_L00_004F84C8(13, 0x7E, i, 0, 0);
    return 0;
}
