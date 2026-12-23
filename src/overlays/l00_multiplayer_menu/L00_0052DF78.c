/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

extern s32 func_L00_00530260(s32, void **);
extern s32 func_L00_00534F68(s32 (*)(s32, void **), s32, s32, s32, s32);

/* X509_digest: Computes the digest of the encoded certificate with the given digest type.
 * Parameters: data the certificate, type the digest, md the output, len receives the length. */
s32 func_L00_0052DF78(s32 data, s32 type, s32 md, s32 len) {
    return func_L00_00534F68(func_L00_00530260, type, data, md, len);
}
