#include "common.h"
#include "names/levels.h"

// `X509_PUBKEY_get` on +0x18 of the object at +0x4, or 0 when there is none.

typedef struct X509CertInfo {
    char _p0[0x18];
    s32 public_key;
} X509CertInfo;

typedef struct X509Certificate {
    char _p0[0x4];
    X509CertInfo * cert_info;
} X509Certificate;

extern s32 X509_PUBKEY_get(s32 arg0);

/* Returns the decoded public key of a certificate, or 0 if there is no certificate information. */
s32 x509_get_pubkey(X509Certificate *cert) {
    if (cert == 0 || cert->cert_info == 0) {
        return 0;
    }
    return X509_PUBKEY_get(cert->cert_info->public_key);
}
