#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern char d2i_x509_callback[];
extern char str_certificate[];
extern s32 pem_asn1_read_bio(char *, char *, s32, s32, s32);

/* Reads an X.509 certificate from a PEM stream through pem_asn1_read_bio. */
s32 pem_read_bio_x509(s32 bio, s32 out, s32 password_cb) {
    return pem_asn1_read_bio(d2i_x509_callback, str_certificate, bio, out, password_cb);
}
