/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 func_L00_00535538(s32);

/* Return the numeric ASN.1 version from the certificate information. */
s32 func_L00_0052D6F8(s32 **certificate) {
    return func_L00_00535538(*certificate[1]);
}
