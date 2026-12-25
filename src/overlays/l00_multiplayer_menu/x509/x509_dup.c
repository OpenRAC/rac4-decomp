#include "common.h"
#include "names/levels.h"

extern void i2d_X509_NAME(void);
extern void d2i_X509_NAME(void);
extern void ASN1_dup(void *, void *, void *);

/* Duplicates an object by encoding it and decoding the copy, probably an X.509 name. */
void X509_dup(void *source) {
    ASN1_dup(i2d_X509_NAME, d2i_X509_NAME, source);
}
