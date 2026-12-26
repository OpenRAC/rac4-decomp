#include "common.h"
#include "names/levels.h"

extern void evp_cipher_update(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* Runs the operation's cipher over the input, writes the output and its length, and returns 0. */
s32 crypto_encrypt_update(void *operation, s32 in, s32 in_len, s32 out, s32 out_len) {
    evp_cipher_update((*(s32 *)((u8 *)(operation) + 0x1C)), out, out_len, in, in_len);
    return 0;
}
