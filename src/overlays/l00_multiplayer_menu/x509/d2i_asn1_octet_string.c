#include "common.h"
#include "names/levels.h"

extern s32 d2i_ASN1_bytes(s32, s32, s32, s32, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* Decodes an OCTET STRING (tag 4); reports an error and returns 0 on failure. */
s32 d2i_ASN1_OCTET_STRING(s32 out, s32 pp, s32 length) {
    s32 string = d2i_ASN1_bytes(out, pp, length, 4, 0);
    if (string == 0) {
        ERR_put_error(0xD, 0x82, 4, 0, 0);
        return 0;
    }
    return string;
}
