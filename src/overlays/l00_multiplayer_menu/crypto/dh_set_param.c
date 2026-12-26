#include "common.h"
#include "names/levels.h"

// Call `crypto_attrs_set`(+0x4, 0x12, arg1, 2, arg2, arg3, 0x12).

typedef struct DhContext {
    char _p0[0x4];
    s32 attributes;
} DhContext;

extern s32 crypto_attrs_set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

/* Stores length bytes of data as DH attribute id in group 0x12. */
s32 dh_set_param(DhContext *dh, s32 id, s32 data, s32 length) {
    return crypto_attrs_set(dh->attributes, 0x12, id, 2, data, length, 0x12);
}
