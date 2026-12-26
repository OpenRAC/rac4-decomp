#include "common.h"
#include "names/levels.h"

typedef struct X509Certificate X509Certificate;
typedef struct X509CertInfo X509CertInfo;
typedef struct X509Validity X509Validity;
struct X509Validity {
    char _p0[0x4];
    s32 not_after;
};
struct X509CertInfo {
    char _p0[0x10];
    X509Validity *validity;
};
struct X509Certificate {
    char _p0[0x4];
    X509CertInfo *cert_info;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the end of the certificate's validity period. */
s32 x509_get_not_after(X509Certificate *cert) {
    return cert->cert_info->validity->not_after;
}
