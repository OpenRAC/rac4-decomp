/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
void func_L00_0053F170(s32, s32, u64, s32, void *, s32);
/* Encrypts or decrypts length bytes with DES in CBC mode, using the context's schedule, IV and
   direction. */
void des_cbc_cipher(u8 *ctx, s32 out, s32 in, u32 length) {
    func_L00_0053F170(in, out, length, *(s32 *)(ctx + 0x78),
                      ctx + 0x2C, *(s32 *)(ctx + 4));
}
