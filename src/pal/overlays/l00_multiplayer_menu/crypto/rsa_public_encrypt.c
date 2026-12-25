/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004EA8A0. */
#include "common.h"
#include "names/pal/levels.h"

extern void *rsa_get_method_ctx(void *);
extern s32 crypto_method_public_encrypt(void *, s32, s32, u32, s32, s32, s32);

/* Public-key encrypts the input with an RSA object. Returns the output length, or 0 on failure;
   padding mode 2 passes option 0x800. */
s32 rsa_public_encrypt(s32 a0, s32 a1, s32 a2, void *a3, s32 a4) {
    s32 flag = 0x800;
    s32 ret = 0;
    void *p;
    s32 buf[1];

    if (a4 != 2) {
        flag = 0;
    }
    p = rsa_get_method_ctx(a3);
    if (p != 0) {
        if (crypto_method_public_encrypt(p, a2, (s32)buf, 0xFFFFFFFF, a1, a0, flag) == 0) {
            ret = buf[0];
        }
    }
    return ret;
}
