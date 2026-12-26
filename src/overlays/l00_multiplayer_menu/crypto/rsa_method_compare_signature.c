/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_memcmp();
extern void func_004FAD28(s32);
extern void *crypto_malloc();
extern s32 rsa_public_decrypt_by_mode();

/* Public-decrypts a signature into a temporary buffer and compares its trailing bytes with the
   expected digest; stores 1 in the result flag on a match. */
s32 rsa_method_compare_signature(s32 ctx, s32 arg1, s32 signature, s32 *matched, s32 signature_len, s32 digest, u32 digest_len, s32 options) {
    u32 len;
    s32 matched_value;
    s32 ret;
    void *block;

    ret = 1;
    block = crypto_malloc(signature_len);
    matched_value = 0;
    if (block != 0) {
        ret = rsa_public_decrypt_by_mode(ctx, 4, block, &len, signature_len, signature, signature_len, options);
        if (ret == 0 && len >= digest_len) {
            matched_value = libc_memcmp(digest, (s32)block + (len - digest_len), digest_len) == 0;
        }
    }
    if (matched != 0) {
        *matched = matched_value;
    }
    if (block != 0) {
        func_004FAD28((s32)block);
    }
    return ret;
}
