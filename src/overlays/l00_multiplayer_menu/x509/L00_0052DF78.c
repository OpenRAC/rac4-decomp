/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

extern s32 i2d_X509(s32, void **);
extern s32 asn1_i2d_to_stream(s32 (*)(s32, void **), s32, s32, s32, s32);

/* X509_digest: Computes the digest of the encoded certificate with the given digest type.
 * Parameters: data the certificate, type the digest, md the output, len receives the length. */
s32 func_L00_0052DF78(s32 data, s32 type, s32 md, s32 len) {
    return asn1_i2d_to_stream(i2d_X509, type, data, md, len);
}
