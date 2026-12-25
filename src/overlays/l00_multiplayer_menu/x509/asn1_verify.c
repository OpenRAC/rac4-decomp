/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 func_00540FC8(s32);
extern s32 evp_md_ctx_new(void);
extern void *crypto_malloc(s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 func_L00_00519490(s32, s32);
extern void evp_digest_update(s32, void *, s32);
extern void libc_memset(void *, s32, s32);
extern s32 evp_verify_final(s32, s32, s32, s32);
extern void func_004FAD28(void *);
extern void func_L00_0051A7B8(s32);

/* Verifies a signature over data re-encoded with `i2d`, using the digest named by the algorithm
   and the public key. Returns 1 when valid, 0 when wrong, -1 on another error. */
s32 ASN1_verify(s32 (*i2d)(s32, void *), s32 *algorithm, s32 *signature, s32 data, s32 public_key) {
    void *cursor[4];
    s32 result = -1;
    s32 context = 0;
    void *buffer = NULL;
    s32 digest;
    s32 length;

    digest = func_00540FC8(*algorithm);
    if (digest == 0) {
        ERR_put_error(0xD, 0x79, 0x8D, 0, 0);
    } else {
        context = evp_md_ctx_new();
        if (context != 0) {
            length = i2d(data, NULL);
            buffer = crypto_malloc(length);
            if (buffer == NULL) {
                ERR_put_error(0xD, 0x79, 0x21, 0, 0);
            } else {
                cursor[0] = buffer;
                i2d(data, cursor);
                if (func_L00_00519490(context, digest) != 0) {
                    evp_digest_update(context, buffer, length);
                    libc_memset(buffer, 0, length);
                    if (evp_verify_final(context, signature[2], signature[0], public_key) > 0) {
                        result = 1;
                    } else {
                        ERR_put_error(0xD, 0x79, 0x806, 0, 0);
                        result = 0;
                    }
                }
            }
        }
    }
    if (buffer != NULL) {
        func_004FAD28(buffer);
    }
    if (context != 0) {
        func_L00_0051A7B8(context);
    }
    return result;
}
