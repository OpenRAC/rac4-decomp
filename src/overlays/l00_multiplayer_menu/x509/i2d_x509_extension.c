/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 func_00536A58(s32, s32);
extern s32 i2d_ASN1_BOOLEAN(s32 a, u8 **pp);
extern s32 i2d_ASN1_OBJECT(s32, void *);
extern void ASN1_put_object(u8 **pp, s32 constructed, s32 length, s32 tag, s32 xclass);
extern s32 ASN1_object_size(s32 arg0, s32 arg1, s32 arg2);

/* Encodes a certificate extension (object id, optional critical flag, value) as DER. The first
   pass measures, the second writes through `out`; with a null `out` only the length is returned. */
s32 i2d_X509_EXTENSION(void *extension, s32 out) {
    s32 content_length = 0;
    s32 cursor_ref;
    s32 pass = 0;
    s32 total_length = 0;
    void *self = extension;
    s32 out_ref = out;

    if (self == 0) {
        return 0;
    }
    cursor_ref = 0;
    for (;;) {
        if (pass != 0) {
            total_length = ASN1_object_size(1, content_length, 0x10);
            if (out_ref == 0) {
                return total_length;
            }
            cursor_ref = out_ref;
            ASN1_put_object((u8 **)cursor_ref, 1, content_length, 0x10, 0);
        }
        content_length += i2d_ASN1_OBJECT(*(s32 *)((u8 *)self + 0), (void *)cursor_ref);
        if (*(u64 *)((u8 *)self + 0) & 0xFFFFFFFF00000000ULL) {
            content_length += i2d_ASN1_BOOLEAN(*(s16 *)((u8 *)self + 4), (u8 **)cursor_ref);
        }
        pass++;
        content_length += func_00536A58(*(s32 *)((u8 *)self + 8), cursor_ref);
        if (pass != 1) {
            return total_length;
        }
    }
}
