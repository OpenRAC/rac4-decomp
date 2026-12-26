/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"

extern void DES_ede3_cbc_encrypt(void *input, void *output, long length,
                              s32 ks1, s32 ks2, s32 ks3, void *ivec, s32 enc);

/* Encrypts or decrypts length bytes with triple DES in CBC mode, using the context's schedules,
   IV and direction. */
void des_ede3_cbc_cipher(void *cipher_ctx, void *out, void *in, u32 length) {
    s32 schedules = *(s32 *)((u8 *)cipher_ctx + 0x78);
    DES_ede3_cbc_encrypt(in, out, length, schedules, schedules + 0x180, schedules + 0x300,
                      (u8 *)cipher_ctx + 0x2C, *(s32 *)((u8 *)cipher_ctx + 4));
}
