/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct RsaObject {
    char _p0[0x4];
    s32 f4;
} RsaObject;

typedef struct CryptoAttribute {
    char _p0[0x10];
    u32 f10;
} CryptoAttribute;

extern s32 libc_memcmp();
extern void func_004FAD28(void *);
extern s32 func_0051EC50(void *, void *, u32 *, u32, s32, s32, s32);
extern void *crypto_malloc(unsigned int);
extern s32 crypto_attrs_find(s32, s32, s32, s32, void *, s32);
extern void *rsa_get_method_ctx(RsaObject *);

/* Public-decrypts a signature and compares its last digest_len bytes with the given digest. Returns 1 on
   a match. */
s32 rsa_verify_digest_suffix(s32 arg0, void *digest, u32 digest_len, s32 signature, s32 signature_len, RsaObject *rsa) {
    s32 sp0;
    CryptoAttribute *sp4;
    u32 len;
    void *method_ctx;
    void *block;
    s32 ret;

    ret = 0;
    block = 0;
    sp4 = 0;
    sp0 = 0;
    method_ctx = rsa_get_method_ctx(rsa);
    if (method_ctx != 0 && crypto_attrs_find(rsa->f4, 0x10, 0x10, (s32)&sp0, &sp4, 0) == 0 && sp4 != 0) {
        len = sp4->f10;
        block = crypto_malloc(len);
        if (block != 0 && func_0051EC50(method_ctx, block, &len, len, signature, signature_len, 0) == 0) {
            if (digest_len != 0 && digest_len < len && libc_memcmp(digest, (u8 *)block + (len - digest_len), digest_len) == 0) {
                ret = 1;
            } else {
                ret = 0;
            }
        }
    }
    if (block != 0) {
        func_004FAD28(block);
    }
    return ret;
}
