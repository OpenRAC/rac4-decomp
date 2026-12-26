/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Asn1String {
    s32 length;
    s32 type;
    u8 *data;
    s32 fC;
    s64 f10;
} Asn1String;

extern s32 libc_memcpy(u8 *, u8 *, s32);
extern void func_004FAD28(void *);
extern void func_005362F8(void *);
extern void ERR_put_error(int, int, int, int, int);
extern void *crypto_malloc(unsigned int);
extern s32 ASN1_get_object(u8 **pp, s64 *len, s32 *tagOut, s32 *classOut, s64 remain);
extern Asn1String *d2i_ASN1_BIT_STRING(Asn1String **a, u8 **pp, s64 length);
extern void *ASN1_OCTET_STRING_new(void);
extern u64 asn1_tag_type_masks[];

/* Decodes a string of one of the types allowed by the bit mask (a bit string goes to its own
   decoder) into a new or given object. Returns null after recording an error. */
Asn1String *d2i_ASN1_type_bytes(Asn1String **out, u8 **cursor, s64 length, s64 mask) {
    Asn1String *string;
    u8 *read;
    u8 *data;
    s64 len;
    s32 tag;
    s32 tag_class;
    s32 info;
    s32 err;

    string = 0;
    read = *cursor;
    info = ASN1_get_object(&read, &len, &tag, &tag_class, length);
    if ((info & 0x80) || length - (read - *cursor) < len) {
        err = 0x65;
        goto fail;
    }
    if (tag >= 0x20) {
            err = 0x87;
            goto fail;
        }
        if (!(mask & asn1_tag_type_masks[tag])) {
            err = 0x96;
            goto fail;
        }
        if (tag == 3) {
            return d2i_ASN1_BIT_STRING(out, cursor, length);
        }
        if (out == 0 || *out == 0) {
            string = ASN1_OCTET_STRING_new();
            if (string == 0) {
                return 0;
            }
        } else {
            string = *out;
        }
        if (len != 0) {
            data = crypto_malloc((s32)len + 1);
            err = 0x21;
            if (data == 0) {
                goto fail;
            }
            libc_memcpy(data, read, (s32)len);
            data[(s32)len] = 0;
            read += len;
        } else {
            data = 0;
        }
        if (string->data != 0) {
            func_004FAD28(string->data);
        }
        string->length = (s32)len;
        string->data = data;
        string->type = tag;
        if (out != 0) {
            *out = string;
        }
        *cursor = read;
        return string;
fail:
    ERR_put_error(0xD, 0x86, err, 0, 0);
    if (string != 0 && (out == 0 || *out != string)) {
        func_005362F8(string);
    }
    return 0;
}
