/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004ED578. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    long flags;
} Asn1String;

extern s32 i2d_ASN1_OCTET_STRING(Asn1String *, u8 **);
extern s32 rsa_size(void *);
extern s32 rsa_private_encrypt(s32, u8 *, u8 *, void *, s32);
extern void *crypto_malloc_ntsc(s32);
extern void crypto_free(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void libc_memset(void *, s32, s32);

/* Wraps the data as a DER octet string and signs it with the RSA private key. Returns 1 and the
   signature length, or 0 if the data is too long or memory runs out. */
s32 RSA_sign_ASN1_OCTET_STRING(s32 type, u8 *data, u32 data_length, u8 *signature, u32 *signature_length, void *rsa) {
    Asn1String sig;
    s32 i, j, ret = 0;
    u8 *cursor, *buffer;

    sig.type = 4;
    sig.length = data_length;
    sig.data = data;

    i = i2d_ASN1_OCTET_STRING(&sig, 0);
    j = rsa_size(rsa);
    if ((i - 1) > j) {
        ERR_put_error(4, 0x80, 0x6F, 0, 0);
        return 0;
    }
    buffer = crypto_malloc_ntsc((u32)j + 1);
    if (buffer == 0) {
        ERR_put_error(4, 0x80, 0x21, 0, 0);
        return 0;
    }
    cursor = buffer;
    i2d_ASN1_OCTET_STRING(&sig, &cursor);
    i = rsa_private_encrypt(i, buffer, signature, rsa, 1);
    if (i > 0) {
        *signature_length = i;
        ret = 1;
    }
    libc_memset(buffer, 0, (u32)j + 1);
    crypto_free(buffer);
    return ret;
}
