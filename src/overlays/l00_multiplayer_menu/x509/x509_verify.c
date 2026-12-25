#include "common.h"
#include "names/levels.h"

extern void i2d_X509_CINF(void);
extern void ASN1_verify(void *, s32, s32, s32, s32);

/* Checks the certificate's signature with the given public key. */
void X509_verify(s32 *cert, s32 key) {
    ASN1_verify(i2d_X509_CINF, cert[2], cert[3], cert[1], key);
}
