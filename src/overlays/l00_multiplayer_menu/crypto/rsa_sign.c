/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 rsa_size(void *);
extern s32 rsa_private_encrypt(s32, u8 *, u8 *, void *, s32);
extern void *crypto_malloc(s32);
extern void crypto_free(void *);
extern void libc_memset(void *, s32, s32);
typedef struct {
    u8 *f0;
    u8 *f4;
    s32 f8;
    s32 fC;
} Type1;
typedef struct {
    s32 f0;
    void *f4;
} Type2;
typedef struct {
    Type1 *f0;
    Type2 *f4;
} AlgorithmIdentifier;
typedef struct {
    s32 f0;
    s32 f4;
    u8 *f8;
    long fC;
} Asn1String;
typedef struct {
    AlgorithmIdentifier *f0;
    Asn1String *f4;
} X509Signature;
extern void *obj_nid2obj(s32);
extern s32 i2d_X509_SIG(X509Signature *, u8 **);

/* Encodes the digest with its algorithm identifier in DER and signs it with the RSA private key.
   Returns 1 on success. */
s32 RSA_sign(s32 type, u8 *digest_data, u32 digest_length, u8 *signature, u32 *signature_length, void *rsa) {
    X509Signature info;
    Type2 null_parameter;
    s32 length, width, ok = 1;
    u8 *cursor, *encoded;
    AlgorithmIdentifier algorithm;
    Asn1String digest_string;

    info.f0 = &algorithm;
    info.f0->f0 = obj_nid2obj(type);
    if (info.f0->f0 == 0) {
        ERR_put_error(4, 0x7E, 0x78, 0, 0);
        return 0;
    }
    if (info.f0->f0->fC == 0) {
        ERR_put_error(4, 0x7E, 0x77, 0, 0);
        return 0;
    }
    null_parameter.f0 = 5;
    null_parameter.f4 = 0;
    info.f0->f4 = &null_parameter;

    info.f4 = &digest_string;
    info.f4->f8 = digest_data;
    info.f4->f0 = digest_length;

    length = i2d_X509_SIG(&info, 0);
    width = rsa_size(rsa);
    if (length - 1 > width) {
        ERR_put_error(4, 0x7E, 0x6F, 0, 0);
        return 0;
    }
    encoded = crypto_malloc(width + 1);
    if (encoded == 0) {
        ERR_put_error(4, 0x7E, 0x21, 0, 0);
        return 0;
    }
    cursor = encoded;
    i2d_X509_SIG(&info, &cursor);
    length = rsa_private_encrypt(length, encoded, signature, rsa, 1);
    if (length <= 0) {
        ok = 0;
    } else {
        *signature_length = length;
    }

    libc_memset(encoded, 0, width + 1);
    crypto_free(encoded);
    return ok;
}
