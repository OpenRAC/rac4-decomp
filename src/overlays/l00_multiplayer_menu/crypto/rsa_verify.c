/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Asn1String;

typedef struct {
    s32 *unk0;
    Asn1String *unk4;
} X509Signature;

extern s32 libc_memcmp(s32, s32, s32);
extern void libc_memset(void *, s32, s32);
extern void func_004FAD28(void *);
extern s32 func_005267D0(s32, s32, void *, s32, s32);
extern void ERR_put_error(int, int, int, int, int);
extern void *crypto_malloc(unsigned int);
extern s32 obj_obj2nid(s32 arg0);
extern s32 rsa_size(s32);
extern X509Signature *d2i_X509_SIG(s32, void *, s32);
extern void X509_SIG_free(X509Signature *);

/* Decrypts an RSA signature and returns 1 if its DER digest info has the expected hash type and
   digest. */
s32 RSA_verify(s32 type, s32 digest, s32 digest_length, s32 signature, s32 signature_length, s32 rsa) {
    void *cursor[4];
    s32 ok = 0;
    X509Signature *digest_info = 0;
    void *decrypted;
    s32 length;

    if (signature_length != rsa_size(rsa)) {
        ERR_put_error(4, 0x7F, 0x75, 0, 0);
        return 0;
    }
    decrypted = crypto_malloc(signature_length);
    if (decrypted == 0) {
        ERR_put_error(4, 0x7F, 0x21, 0, 0);
    } else {
        length = func_005267D0(signature_length, signature, decrypted, rsa, 1);
        if (length > 0) {
            cursor[0] = decrypted;
            digest_info = d2i_X509_SIG(0, cursor, length);
            if (digest_info != 0) {
                if (obj_obj2nid(*digest_info->unk0) != type) {
                    ERR_put_error(4, 0x7F, 0x76, 0, 0);
                } else if (digest_info->unk4->unk0 != digest_length || libc_memcmp(digest, digest_info->unk4->unk8, digest_length) != 0) {
                    ERR_put_error(4, 0x7F, 0x67, 0, 0);
                } else {
                    ok = 1;
                }
            }
        }
    }
    if (digest_info != 0) {
        X509_SIG_free(digest_info);
    }
    libc_memset(decrypted, 0, signature_length);
    func_004FAD28(decrypted);
    return ok;
}
