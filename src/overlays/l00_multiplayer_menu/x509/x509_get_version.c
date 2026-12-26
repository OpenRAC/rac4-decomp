/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 ASN1_INTEGER_get(s32);

/* Return the numeric ASN.1 version from the certificate information. */
s32 x509_get_version(s32 **certificate) {
    return ASN1_INTEGER_get(*certificate[1]);
}
