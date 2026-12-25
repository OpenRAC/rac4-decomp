#include "common.h"
#include "names/levels.h"

extern s32 func_0051ECA0(void *, s32, s32 *, u32, s32, s32, s32);

/* Passes the input to the RSA method's public encrypt entry with padding mode -1 and returns its
   status. */
s32 crypto_rsa_public_encrypt(u8 *operation, s32 out, s32 out_len, s32 in, s32 *in_len) {
    return func_0051ECA0(*(void **)(operation + 0x1C), in, in_len, 0xFFFFFFFF, out, out_len, 0);
}
