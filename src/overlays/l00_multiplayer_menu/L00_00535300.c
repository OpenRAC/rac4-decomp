/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004F94F0 (L39); names from relocations vs retail. */
#include "common.h"


extern void *func_0011A370(void *, const void *, unsigned int);

typedef struct S_004F8B88 { s32 length; s32 type; u8 *data; s32 pad; s64 flags; } S_004F8B88;

extern S_004F8B88 *func_L00_00536290(s32);

extern void func_L00_005362F8(S_004F8B88 *);

extern s32 func_L00_00535C18(u8 **, long *, s32 *, s32 *, long);

extern void *func_L00_004FACD8(s32);
extern void func_L00_004FAD28(void *);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);

/* follows OpenSSL's d2i_ASN1_INTEGER */
S_004F8B88 *func_L00_00535300(S_004F8B88 **a, u8 **pp, long length) {
    S_004F8B88 *ret;
    u8 *p;
    u8 *to;
    u8 *s;
    long len;
    s32 inf;
    s32 tag;
    s32 xclass;
    s32 i;

    if (a == 0 || *a == 0) {
        if ((ret = func_L00_00536290(2)) == 0) {
            return 0;
        }
        ret->type = 2;
    } else {
        ret = *a;
    }

    p = *pp;
    inf = func_L00_00535C18(&p, &len, &tag, &xclass, length);
    if (inf & 0x80) {
        i = 0x65;
        goto err;
    }
    if (len > length - (p - *pp)) {
        i = 0x65;
        goto err;
    }
    if (tag != 2) {
        i = 0x71;
        goto err;
    }

    s = func_L00_004FACD8((s32)len + 1);
    if (s == 0) {
        i = 0x21;
        goto err;
    }
    to = s;
    if (*p & 0x80) {
        ret->type = 0x102;
        if (*p == 0xFF) {
            p++;
            len--;
        }
        for (i = len; i > 0; i--) {
            *to++ = ~*p++ + 1;
        }
    } else {
        ret->type = 2;
        if (*p == 0 && len != 1) {
            p++;
            len--;
        }
        func_0011A370(s, p, len);
        p += len;
    }
    if (ret->data != 0) {
        func_L00_004FAD28(ret->data);
    }
    ret->data = s;
    ret->length = len;
    if (a != 0) {
        *a = ret;
    }
    *pp = p;
    return ret;
err:
    func_L00_004F84C8(0xD, 0x80, i, 0, 0);
    if (ret != 0 && (a == 0 || *a != ret)) {
        func_L00_005362F8(ret);
    }
    return 0;
}
