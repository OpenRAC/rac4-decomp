/* cflags: @ee29 -O2 -G0 */
#include "menu_packet_parser.h"
#include "names/core.h"
#include "names/levels.h"

typedef union Asn1Length {
    s64 l;
    s32 w;
} Asn1Length;

typedef struct Asn1DecodeContext {
    s32 p;
    s32 eos;
    s32 error;
    s32 inf;
    s32 tag;
    s32 xclass;
    Asn1Length slen;
    s32 max;
    s32 q;
    s32 *pp;
    s32 line;
} Asn1DecodeContext;

typedef struct X509NameEntry {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 set_number;
} X509NameEntry;

typedef struct PointerStack {
    s32 count;
    X509NameEntry **items;
} PointerStack;

typedef struct BufMem {
    s32 length;
    u8 *data;
} BufMem;

struct MenuPacketParseObject {
    s32 f0;
    s32 f4;
    s32 f8;
    BufMem *fC;
};

extern void *libc_memcpy(u8 *, u8 *, s32);
extern void func_00536A10(s32);
extern void ERR_put_error(int, int, int, int, int);
extern s32 sk_pop(PointerStack *arg0);
extern s32 buf_mem_grow(BufMem *, s32);
extern s32 asn1_Finish(void *object);
extern s32 asn1_GetSequence(Asn1DecodeContext *arg0, s64 *arg1);
extern void asn1_add_error(s32 arg0, s32 arg1);
extern MenuPacketParseObject *X509_NAME_new(void);
extern void X509_NAME_free(MenuPacketParseObject *);
extern void *d2i_ASN1_SET(void *, Asn1DecodeContext *, s64, void *, void *, s32, s32);
extern s32 asn1_check_infinite_end(void *, s64);
extern char d2i_X509_NAME_ENTRY[];
extern char func_L00_0054651C[];

/* Decodes a DER distinguished name (a SEQUENCE of SETs of entries), numbering each SET's entries
   and keeping the original bytes. Returns the name, or null on error. */
MenuPacketParseObject *d2i_X509_NAME(MenuPacketParseObject **out, s32 *pp, s64 length) {
    Asn1DecodeContext c;
    s64 remaining;
    s32 index;
    s32 set_number;
    s32 start;
    s32 size;
    MenuPacketParseObject *name;

    set_number = 0;
    index = 0;
    remaining = length;
    c.error = 4;
    c.pp = pp;
    c.q = *pp;
    if (out != NULL && *out != NULL) {
        name = *out;
    } else if ((name = X509_NAME_new()) == NULL) {
        {
            c.line = 0xB0;
            goto fail;
        }
    }
    start = *pp;
    while (((PointerStack *)name->f4)->count > 0) {
        func_00536A10(sk_pop((PointerStack *)name->f4));
    }
    c.p = *pp;
    c.max = remaining ? *pp + (s32)remaining : 0;
    if (asn1_GetSequence(&c, &remaining) == 0) {
        c.line = 0xBB;
        goto fail;
    }
    for (;;) {
        if (!(c.inf & 1)) {
            if (c.slen.l <= 0) {
                break;
            }
        } else if ((c.eos = asn1_check_infinite_end(&c, c.slen.l)) != 0) {
            break;
        }
        c.q = c.p;
        if (d2i_ASN1_SET(&name->f4, &c, c.slen.l, d2i_X509_NAME_ENTRY,
                              func_00536A10, 0x11, 0) == 0) {
            c.line = 0xC0;
            goto fail;
        }
        c.slen.l -= c.p - c.q;
        while (index < ((PointerStack *)name->f4)->count) {
            ((PointerStack *)name->f4)->items[index++]->set_number = set_number;
        }
        set_number++;
    }
    size = c.p - start;
    if (buf_mem_grow(name->fC, size) == 0) {
        goto fail;
    }
    libc_memcpy(name->fC->data, (u8 *)start, size);
    name->fC->length = size;
    name->f8 = 0;
    if (asn1_Finish(&c) == 0) {
        c.line = 0xCF;
        goto fail;
    }
    *pp = c.p;
    if (out != NULL) {
        *out = name;
    }
    return name;
fail:
    ERR_put_error(0xD, 0xA7, c.error, 0, 0);
    asn1_add_error(*pp, c.q - *pp);
    if (name != NULL && (out == NULL || *out != name)) {
        X509_NAME_free(name);
    }
    return NULL;
}
