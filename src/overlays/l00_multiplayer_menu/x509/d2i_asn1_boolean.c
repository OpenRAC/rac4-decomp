/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004F8E00 (src/levels/39_multiplayer_menu/L39_004F8A78.c, GPL-3.0), the same code in both games. */

extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ASN1_get_object(u8 **, long *, s32 *, s32 *, long);
/* Decodes a DER BOOLEAN and stores it in *out when not null. Returns the value, or -1 after
   reporting an error. */
s32 d2i_ASN1_BOOLEAN(s32 *out, u8 **pp, long length) {
    s32 value = -1;
    u8 *p;
    long content_length;
    s32 header_flags, tag, xclass;
    s32 reason = 0;
    p = *pp;
    header_flags = ASN1_get_object(&p, &content_length, &tag, &xclass, length);
    if (header_flags & 0x80) {
        reason = 0x65;
        goto err;
    }
    if (tag != 1) {
        reason = 0x75;
        goto err;
    }
    if (content_length != 1) {
        reason = 0x6C;
        goto err;
    }
    value = (s32)*(p++);
    if (out != 0) {
        *out = value;
    }
    *pp = p;
    return value;
err:
    ERR_put_error(13, 0x7D, reason, 0, 0);
    return value;
}
