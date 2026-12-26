/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct DhContext {
    char _p0[0x4];
    s32 attributes;
    char _p8[0x4];
    s32 context;
} DhContext;

typedef struct CryptoAttr {
    char _p0[0xC];
    s32 data;
    s32 length;
} CryptoAttr;

typedef struct FetchedParam {
    char _p0[0xC];
    s32 data;
    s32 length;
    char _p14[0xC];
} FetchedParam;

extern s32 crypto_method_get_param(s32 arg0, FetchedParam *arg1, s32 arg2, s32 arg3);
extern void crypto_attr_clear(FetchedParam *arg0);
extern void crypto_attr_free(FetchedParam *arg0);
extern s32 crypto_attrs_set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern s32 crypto_attrs_find(s32, s32, s32, s32, void *, s32);

/* Finds DH attribute id, fetching it from the key method and caching it on the first miss.
   Returns 0 with its data and length, or 1 with both cleared. */
s32 dh_get_param(DhContext *dh, s32 id, s32 *data, s32 *length) {
    FetchedParam buf;
    CryptoAttr *attribute;
    s32 may_fetch;

    may_fetch = 1;
    attribute = 0;
loop:
    if (crypto_attrs_find(dh->attributes, 0x12, id, 0, &attribute, 0) == 0) {
        if (data != 0) {
            *data = attribute->data;
        }
        if (length != 0) {
            *length = attribute->length;
        }
        return 0;
    }
    {
        if (dh->context == 0 || may_fetch == 0) {
            goto out;
        }
        may_fetch = 0;
        crypto_attr_clear(&buf);
        if (crypto_method_get_param(dh->context, &buf, id, 0) != 0) {
            goto out;
        }
        if (buf.length == 0) {
            crypto_attr_free(&buf);
            goto out;
        }
        if (crypto_attrs_set(dh->attributes, 0x12, id, 2, buf.data, buf.length, 0x12) != 0) {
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
