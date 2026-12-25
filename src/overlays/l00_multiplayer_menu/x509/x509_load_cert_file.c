/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

s32 func_0053BEE0(void);
void ERR_put_error(s32, s32, s32, s32, s32);
s32 bio_new(s32);
void bio_free(s32);
s32 bio_ctrl(s32, s32, s32, s32);
void err_clear_error(void);
s64 err_peek_error(void);
s32 pem_read_bio_x509(s32, s32, s32);
s32 func_L00_0052DF18(s32, s32);
void X509_free(s32);
s32 X509_STORE_add_cert(s32, s32);

/* Loads certificates from a file into the lookup's store: type 1 reads every PEM certificate,
   type 2 one DER certificate. Returns the number added or the add result, and 1 for a null file
   name. */
s32 x509_load_cert_file(u8 *lookup, s32 path, s32 type) {
    s32 result = 0;
    s32 cert = 0;
    s32 count = 0;
    s32 bio;

    if (path == 0) {
        return 1;
    }
    bio = bio_new(func_0053BEE0());
    if (bio == 0 || bio_ctrl(bio, 0x6C, 3, path) <= 0) {
        ERR_put_error(0xB, 0xE0, 0x802, 0, 0);
    } else if (type == 1) {
        for (;;) {
            cert = pem_read_bio_x509(bio, 0, 0);
            if (cert == 0) {
                if ((s32)(err_peek_error() & 0xFFF) == 0x6C && count > 0) {
                    break;
                }
                ERR_put_error(0xB, 0xE0, 0x809, 0, 0);
                goto done;
            }
            if (X509_STORE_add_cert(*(s32 *)(lookup + 0x10), cert) == 0) {
                goto done;
            }
            count++;
            X509_free(cert);
        }
        result = count;
        err_clear_error();
    } else if (type == 2) {
        cert = func_L00_0052DF18(bio, 0);
        if (cert == 0) {
            ERR_put_error(0xB, 0xE0, 0x80D, 0, 0);
        } else {
            result = X509_STORE_add_cert(*(s32 *)(lookup + 0x10), cert);
        }
    } else {
        ERR_put_error(0xB, 0xE0, 0x9A, 0, 0);
    }
done:
    if (cert != 0) {
        X509_free(cert);
    }
    if (bio != 0) {
        bio_free(bio);
    }
    return result;
}
