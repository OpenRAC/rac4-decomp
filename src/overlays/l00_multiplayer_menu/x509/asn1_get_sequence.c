/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Asn1ParseContext {
    s32 cursor;
    s32 f4;
    s32 error;
    s32 header_flags;
    s32 tag;
    s32 f14;
    s64 remaining;
    s32 f20;
    s32 f24;
    s32 *f28;
} Asn1ParseContext;
typedef union Asn1Length {
    s64 l;
    s32 w;
} Asn1Length;
s32 ASN1_get_object(Asn1ParseContext *, s64 *, s32 *, s32 *, s64);
/* Runs the step callback and updates the remaining count; returns 1 on success. */
s32 asn1_GetSequence(Asn1ParseContext *arg0, Asn1Length *arg1) {
    s32 saved = arg0->cursor;
    s32 status;
    status = ASN1_get_object(arg0, &arg0->remaining, &arg0->tag, &arg0->f14, arg1->l);
    arg0->header_flags = status;
    if (status & 0x80) {
        arg0->error = 6;
        return 0;
    }
    if (arg0->tag != 0x10) {
        arg0->error = 7;
        return 0;
    }
    arg1->l -= arg0->cursor - saved;
    if (arg0->f20 != 0 && arg1->l < 0) {
        arg0->error = 8;
        return 0;
    }
    if (arg0->header_flags == 0x21) {
        arg0->remaining = *arg0->f28 + (s32)arg1->l - arg0->cursor;
    }
    arg0->f4 = 0;
    return 1;
}
