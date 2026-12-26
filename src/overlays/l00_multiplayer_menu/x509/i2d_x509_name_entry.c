/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct X509NameEntry X509NameEntry;
struct X509NameEntry {
    char _p0[0x4];
    s32 object;
    void *value;
};

extern s32 i2d_ASN1_OBJECT(s32, void *);
extern void ASN1_put_object(void *, s32, s32, s32, s32);
extern s32 ASN1_object_size(s32, s32, s32);
extern s32 i2d_ASN1_bytes_default(void *arg0, s32 arg1);

/* Computes a combined size of two parts, then optionally serializes both into a cursor. */
s32 i2d_X509_NAME_ENTRY(X509NameEntry *arg0, s32 *arg1) {
    s32 cur;
    s32 size;
    s32 ret;

    if (arg0 == NULL) {
        return 0;
    }
    size = i2d_ASN1_OBJECT(arg0->object, NULL);
    size += i2d_ASN1_bytes_default(arg0->value, 0);
    ret = ASN1_object_size(1, size, 0x10);
    if (arg1 == NULL) {
        return ret;
    }
    cur = *arg1;
    ASN1_put_object(&cur, 1, size, 0x10, 0);
    i2d_ASN1_OBJECT(arg0->object, &cur);
    i2d_ASN1_bytes_default(arg0->value, (s32)&cur);
    *arg1 = cur;
    return ret;
}
