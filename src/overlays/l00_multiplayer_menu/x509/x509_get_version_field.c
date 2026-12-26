/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct { int version; } X509CertInfo;
typedef struct { int f0; X509CertInfo *cert_info; } X509Cert;

/* Returns the first field of the certificate info record of a certificate (its version value), or
 * 0 for a null certificate. Parameter a is the certificate. */
int x509_get_version_field(X509Cert *a) {
    if (a == 0) return 0;
    return a->cert_info->version;
}
