#include "common.h"
#include "names/levels.h"

// `X509_PUBKEY_get` on +0x18 of the object at +0x4, or 0 when there is none.

typedef struct Type2 {
    char _p0[0x18];
    s32 f18;
} Type2;

typedef struct Type1 {
    char _p0[0x4];
    Type2 * f4;
} Type1;

extern s32 X509_PUBKEY_get(s32 arg0);

/* Returns the decoded public key of a certificate, or 0 if there is no certificate information. */
s32 x509_get_pubkey(Type1 *cert) {
    if (cert == 0 || cert->f4 == 0) {
        return 0;
    }
    return X509_PUBKEY_get(cert->f4->f18);
}
