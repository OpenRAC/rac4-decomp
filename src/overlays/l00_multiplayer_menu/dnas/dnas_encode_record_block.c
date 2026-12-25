/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_triple_cbc_encrypt(s32, s32, s32, s32, s32, s32, s32, s32);

/* Encrypts an 8-byte block with a three-key CBC request, taking the keys and IV from consecutive
   8-byte fields of the material. */
s32 dnas_encode_record_block(s32 block, s32 input, s32 material, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return dnas_triple_cbc_encrypt(input, material, material + 8, material + 16, block, material + 24, 1, arg7);
}
