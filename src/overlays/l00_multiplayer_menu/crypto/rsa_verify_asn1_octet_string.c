/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 func_0011A2DC(s32, s32, s32);
extern void libc_memset(void *, s32, s32);
extern void func_004FAD28(void *);
extern s32 func_005267D0(s32, s32, void *, s32, s32);
extern void func_005362F8(void *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc(s32);
extern s32 rsa_size(s32);
extern s32 *d2i_ASN1_OCTET_STRING(s32, void **, s32);

/* Decrypts an RSA signature with the public key and returns 1 if it holds a DER octet string
   equal to the data. */
s32 RSA_verify_ASN1_OCTET_STRING(s32 arg0, s32 data, s32 data_length, s32 signature, s32 signature_length, s32 rsa) {
    void *cursor[4];
    s32 result;
    s32 *octet_string;
    void *decrypted;
    s32 length;

    result = 0;
    octet_string = NULL;
    if (signature_length != rsa_size(rsa)) {
        ERR_put_error(4, 0x81, 0x75, 0, 0);
        return 0;
    }
    decrypted = crypto_malloc(signature_length);
    if (decrypted == NULL) {
        ERR_put_error(4, 0x81, 0x21, 0, 0);
    } else {
        length = func_005267D0(signature_length, signature, decrypted, rsa, 1);
        if (length > 0) {
            cursor[0] = decrypted;
            octet_string = d2i_ASN1_OCTET_STRING(0, cursor, length);
            if (octet_string != NULL) {
                if (octet_string[0] != data_length || func_0011A2DC(data, octet_string[2], data_length) != 0) {
                    ERR_put_error(4, 0x81, 0x67, 0, 0);
                } else {
                    result = 1;
                }
            }
        }
    }
    if (octet_string != NULL) {
        func_005362F8(octet_string);
    }
    libc_memset(decrypted, 0, signature_length);
    func_004FAD28(decrypted);
    return result;
}
