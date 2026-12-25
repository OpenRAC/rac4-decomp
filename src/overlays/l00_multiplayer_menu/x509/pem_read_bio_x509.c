#include "common.h"
#include "names/levels.h"

extern char D_00530340[];
extern char D_004AE210[];
extern s32 pem_asn1_read_bio(char *, char *, s32, s32, s32);

/* Reads an X.509 certificate from a PEM stream through pem_asn1_read_bio. */
void pem_read_bio_x509(s32 bio, s32 out, s32 password_cb) {
    pem_asn1_read_bio(D_00530340, D_004AE210, bio, out, password_cb);
}
