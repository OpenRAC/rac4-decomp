/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004DC2D0 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern s32 crypto_method_private_encrypt(void *, s32, s32, u32, s32, s32, s32);

/* Pass length bytes of input to RSA mode 3 for public encrypt. Return
 * method status with the result in out and out_len. */
s32 crypto_rsa_private_encrypt(void *operation, s32 input, s32 length, s32 out, s32 out_len) {
    return crypto_method_private_encrypt(*(void **)((char *)operation + 0x1C), out, out_len, 0xFFFFFFFF, input, length, 0);
}
