/* Ported from func_L39_004E36B0 in OpenRAC rac3-uya-decomp-pal (src/levels/39_multiplayer_menu/L39_004E36B0.c, GPL-3): the rac3 contributors' C, renamed to rac4's symbols. */
/* cflags: -O2 -G0 */
#include "common.h"
#include "names/levels.h"
extern s32 rsa_method_private_encrypt(void *, s32, u8 *, u32 *, u32, s32, s32, s32);
extern s32 rsa_method_private_decrypt(void *, s32, s32, u32 *, u32, s32, u32, s32);
extern s32 rsa_method_public_encrypt(void *, s32, s32, u32 *, u32, s32, u32, s32);
extern s32 rsa_method_compare_signature(void *, s32, s32, u32 *, u32, s32, u32, s32);
extern s32 rsa_public_decrypt_by_mode(void *, s32, s32, u32 *, u32, s32, u32, s32);

/* Routes an RSA method command to its handler: modes 1 and 10 private encrypt, 2 private
   decrypt, 3 public encrypt, 4 public decrypt, 9 signature compare. Returns 2 for any other
   command. */
s32 rsa_method_invoke(void *ctx, s32 command, s32 out, u32 *out_len, u32 capacity, s32 input, u32 input_len, s32 options) {
    switch (command) {
    case 1:
    case 10:
        return rsa_method_private_encrypt(ctx, command, (u8 *)out, out_len, capacity, input, input_len, options);
    case 4:
        return rsa_public_decrypt_by_mode(ctx, command, out, out_len, capacity, input, input_len, options);
    case 2:
        return rsa_method_private_decrypt(ctx, command, out, out_len, capacity, input, input_len, options);
    case 3:
        return rsa_method_public_encrypt(ctx, command, out, out_len, capacity, input, input_len, options);
    case 9:
        return rsa_method_compare_signature(ctx, command, out, out_len, capacity, input, input_len, options);
    }
    return 2;
}
