/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004FADD8. */
#include "common.h"
#include "names/pal/levels.h"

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

extern void *sk_new_ntsc(void *);
extern s32 func_L00_00535C18(u8 **, long *, s32 *, s32 *, long);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 func_L00_005463B0(u8 **, long);
extern void asn1_add_error(u8 *, s32);
extern s32 ssl_session_list_add(void *, void *);
extern void sk_pop_free(void *, void *);
extern void sk_free(void *);

/* Decodes a DER SET or SEQUENCE with the expected tag and class into a stack, decoding each
   element with `d2i`. Returns the stack, or null after freeing a new one. */
void *d2i_ASN1_SET(void **a, u8 **pp, long length, void *(*func)(), void (*free_func)(void *), s32 ex_tag, s32 ex_class) {
    ASN1_CTX c;
    void *ret = 0;
    void *s;

    if (a == 0 || *a == 0) {
        ret = sk_new_ntsc(0);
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
        ERR_put_error(0xD, 0x84, 0x64, 0, 0);
        goto err;
    }
    if (ex_tag != c.tag) {
        ERR_put_error(0xD, 0x84, 0x69, 0, 0);
        goto err;
    }
    if (c.slen + c.p > c.max) {
        ERR_put_error(0xD, 0x84, 0x7D, 0, 0);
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
            ERR_put_error(0xD, 0x84, 0x70, 0, 0);
            asn1_add_error(*pp, c.q - *pp);
            goto err;
        }
        if (!ssl_session_list_add(ret, s)) {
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
            sk_pop_free(ret, free_func);
        } else {
            sk_free(ret);
        }
    }
    return 0;
}
