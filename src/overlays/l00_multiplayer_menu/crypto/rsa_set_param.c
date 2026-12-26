#include "common.h"
#include "names/levels.h"

// True when `crypto_attrs_set`(+0x4, 0x10, arg1, 0, arg2, arg3, 0x12) returns 0.

typedef struct RsaObject {
    char _p0[0x4];
    s32 f4;
} RsaObject;

extern s32 crypto_attrs_set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

/* Stores an attribute of group 0x10 on the RSA object. Returns true on success. */
s32 rsa_set_param(RsaObject *rsa, s32 id, s32 data, s32 length) {
    return crypto_attrs_set(rsa->f4, 0x10, id, 0, data, length, 0x12) == 0;
}
