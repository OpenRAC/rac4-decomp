/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004FADD8. */
#include "common.h"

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
} ASN1_CTX;

extern void *func_L00_00508028(void *);
extern s32 func_L00_00535C18(u8 **, long *, s32 *, s32 *, long);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern s32 func_L00_005463B0(u8 **, long);
extern void func_L00_00536348(u8 *, s32);
extern s32 func_L00_005081E0(void *, void *);
extern void func_L00_00508310(void *, void *);
extern void func_L00_00508838(void *);

void *func_L00_005370E8(void **a, u8 **pp, long length, void *(*func)(), void (*free_func)(void *), s32 ex_tag, s32 ex_class) {
    ASN1_CTX c;
    void *ret = 0;
    void *s;

    if (a == 0 || *a == 0) {
        ret = func_L00_00508028(0);
        if (ret == 0) {
            goto err;
        }
    } else {
        ret = *a;
    }

    c.p = *pp;
    c.max = (length == 0) ? 0 : (c.p + length);

    c.inf = func_L00_00535C18(&c.p, &c.slen, &c.tag, &c.xclass, c.max - c.p);
    if (c.inf & 0x80) {
        goto err;
    }
    if (ex_class != c.xclass) {
        func_L00_004F84C8(0xD, 0x84, 0x64, 0, 0);
        goto err;
    }
    if (ex_tag != c.tag) {
        func_L00_004F84C8(0xD, 0x84, 0x69, 0, 0);
        goto err;
    }
    if (c.slen + c.p > c.max) {
        func_L00_004F84C8(0xD, 0x84, 0x7D, 0, 0);
        goto err;
    }
    if (c.inf == 0x21) {
        c.slen = length + (*pp - c.p);
    }
    c.max = c.p + c.slen;

    while (c.p < c.max) {
        if (((c.inf & 1) == 0) ? (c.slen <= 0) : (c.eos = func_L00_005463B0(&c.p, c.slen))) {
            break;
        }
        s = func(0, &c.p, c.slen, c.max - c.p);
        if (s == 0) {
            func_L00_004F84C8(0xD, 0x84, 0x70, 0, 0);
            func_L00_00536348(*pp, c.q - *pp);
            goto err;
        }
        if (!func_L00_005081E0(ret, s)) {
            goto err;
        }
    }
    if (a != 0) {
        *a = ret;
    }
    *pp = c.p;
    return ret;
err:
    if (ret != 0 && (a == 0 || *a != ret)) {
        if (free_func != 0) {
            func_L00_00508310(ret, free_func);
        } else {
            func_L00_00508838(ret);
        }
    }
    return 0;
}
