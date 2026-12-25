#include "common.h"
#include "names/levels.h"

// Call `crypto_attrs_set`(+0x4, 0x12, arg1, 2, arg2, arg3, 0x12).

typedef struct Type1 {
    char _p0[0x4];
    s32 f4;
} Type1;

extern void crypto_attrs_set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

/* Stores length bytes of data as DH attribute id in group 0x12. */
void dh_set_param(Type1 *dh, s32 id, s32 data, s32 length) {
    crypto_attrs_set(dh->f4, 0x12, id, 2, data, length, 0x12);
}
