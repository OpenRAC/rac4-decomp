/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 *p;
    s32 eos;
    s32 f8;
    s32 inf;
    s32 tag;
    s32 xclass;
    s64 slen;
    u8 *max;
    u8 *q;
    u8 **f28;
    s32 f2C;
} Asn1DecodeContext;

extern void ERR_put_error(int, int, int, int, int);
extern void *sk_new(s32);
extern s32 func_L00_005081E0(void *, void *);
extern void func_L00_00508310(void *, void *);
extern void sk_free(void *);
extern s32 ASN1_get_object(u8 **pp, s64 *len, s32 *tagOut, s32 *classOut, s64 remain);
extern void asn1_add_error(s32 arg0, s32 arg1);
extern s32 asn1_check_infinite_end(void *, s64);

/* Decodes a DER SET or SEQUENCE with the expected tag and class into a stack, decoding each
   element with `d2i`. Returns the stack, or null after freeing a new one. */
void *d2i_ASN1_SET(void **out, u8 **pp, s64 length, void *(*d2i)(void *, u8 **, s64, s32),
                        void *free_element, s32 tag, s32 tag_class) {
    Asn1DecodeContext c;
    void *stack;

    if (out == 0 || *out == 0) {
        if ((stack = sk_new(0)) == 0) {
            goto err;
        }
    } else {
        stack = *out;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : c.p + length;
    c.inf = ASN1_get_object(&c.p, &c.slen, &c.tag, &c.xclass, c.max - c.p);
    if (c.inf & 0x80) {
        goto err;
    }
    if (tag_class != c.xclass) {
        ERR_put_error(0xD, 0x84, 0x64, 0, 0);
        goto err;
    }
    if (tag != c.tag) {
        ERR_put_error(0xD, 0x84, 0x69, 0, 0);
        goto err;
    }
    if (c.max < c.p + c.slen) {
        ERR_put_error(0xD, 0x84, 0x7D, 0, 0);
        goto err;
    }
    if (c.inf == 0x21) {
        c.slen = length + (*pp - c.p);
    }
    c.max = c.p + c.slen;
    while (c.p < c.max) {
        void *element;

        if ((c.inf & 1) == 0 ? (c.slen <= 0) : (c.eos = asn1_check_infinite_end(&c, c.slen))) {
            break;
        }
        if ((element = d2i(0, &c.p, c.slen, c.max - c.p)) == 0) {
            ERR_put_error(0xD, 0x84, 0x70, 0, 0);
            asn1_add_error((s32)*pp, c.q - *pp);
            goto err;
        }
        if (!func_L00_005081E0(stack, element)) {
            goto err;
        }
    }
    if (out != 0) {
        *out = stack;
    }
    *pp = c.p;
    return stack;
err:
    if (stack != 0 && (out == 0 || *out != stack)) {
        if (free_element != 0) {
            func_L00_00508310(stack, free_element);
        } else {
            sk_free(stack);
        }
    }
    return 0;
}
