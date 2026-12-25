/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 {
    char _p0[0x4];
    s32 attributes;
    char _p8[0x4];
    s32 context;
} Type1;

typedef struct Item {
    char _p0[0xC];
    s32 fC;
    s32 f10;
} Item;

typedef struct Buf {
    char _p0[0xC];
    s32 fC;
    s32 f10;
    char _p14[0xC];
} Buf;

extern s32 crypto_method_get_param(s32 arg0, Buf *arg1, s32 arg2, s32 arg3);
extern void func_L00_00520368(Buf *arg0);
extern void crypto_attr_free(Buf *arg0);
extern s32 crypto_attrs_set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern s32 func_L00_005208E8(s32, s32, s32, s32, void *, s32);

/* Finds DH attribute id, fetching it from the key method and caching it on the first miss.
   Returns 0 with its data and length, or 1 with both cleared. */
s32 dh_get_param(Type1 *dh, s32 id, s32 *data, s32 *length) {
    Buf buf;
    Item *attribute;
    s32 may_fetch;

    may_fetch = 1;
    attribute = 0;
loop:
    if (func_L00_005208E8(dh->attributes, 0x12, id, 0, &attribute, 0) == 0) {
        if (data != 0) {
            *data = attribute->fC;
        }
        if (length != 0) {
            *length = attribute->f10;
        }
        return 0;
    }
    {
        if (dh->context == 0 || may_fetch == 0) {
            goto out;
        }
        may_fetch = 0;
        func_L00_00520368(&buf);
        if (crypto_method_get_param(dh->context, &buf, id, 0) != 0) {
            goto out;
        }
        if (buf.f10 == 0) {
            crypto_attr_free(&buf);
            goto out;
        }
        if (crypto_attrs_set(dh->attributes, 0x12, id, 2, buf.fC, buf.f10, 0x12) != 0) {
            crypto_attr_free(&buf);
            goto out;
        }
        crypto_attr_free(&buf);
        goto loop;
    }
out:
    if (data != 0) {
        *data = 0;
    }
    if (length != 0) {
        *length = 0;
    }
    return 1;
}
